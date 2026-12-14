// Exercise the shared transfer backend with synthetic saves on a scratch NAND.
#include "fe10/save_transfer.hpp"

#ifdef __APPLE__
#include <CommonCrypto/CommonCryptor.h>
#endif

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace {
namespace fs = std::filesystem;
using namespace fe10::saves;
using Bytes = std::vector<uint8_t>;
constexpr size_t systemSize = 0x4000, slotSize = 0x18000, bannerSize = 0xf0a0;
constexpr size_t datSize = systemSize + 12 * slotSize;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void env(const char* name, const std::string& value) {
#ifdef _WIN32
    check(_putenv_s(name, value.c_str()) == 0, "could not set test environment");
#else
    check(setenv(name, value.c_str(), 1) == 0, "could not set test environment");
#endif
}

Bytes read(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    check(input.good(), "could not read fixture");
    return Bytes(std::istreambuf_iterator<char>(input), {});
}

void write(const fs::path& path, const Bytes& data) {
    fs::create_directories(path.parent_path());
    std::ofstream output(path, std::ios::binary);
    output.write(reinterpret_cast<const char*>(data.data()), data.size());
    check(output.good(), "could not write fixture");
}

uint32_t crc(const uint8_t* bytes, size_t size) {
    uint32_t value = 0xffffffff;
    for (size_t i = 0; i < size; ++i) {
        value ^= bytes[i];
        for (int bit = 0; bit < 8; ++bit)
            value = (value >> 1) ^ ((value & 1) ? 0xedb88320u : 0);
    }
    return value ^ 0xffffffff;
}

void put32(uint8_t* bytes, uint32_t value) {
    for (int index = 3; index >= 0; --index) {
        bytes[index] = static_cast<uint8_t>(value);
        value >>= 8;
    }
}

void checksum(uint8_t* block, size_t size) {
    put32(block + 0x18, 0);
    put32(block + 0x18, crc(block, size));
}

uint8_t* slot(Bytes& dat, int index) { return dat.data() + systemSize + index * slotSize; }

void makeSlot(Bytes& dat, int index, uint8_t chapter) {
    auto* bytes = slot(dat, index);
    std::memset(bytes, 0, slotSize);
    std::memcpy(bytes, "FE10ADAT", 8);
    bytes[0x30] = static_cast<uint8_t>(index % 6);
    bytes[0x32] = static_cast<uint8_t>(index % 6);
    bytes[0x35] = 1;
    bytes[0x36] = chapter;
    checksum(bytes, slotSize);
}

#ifdef __APPLE__
void testWiiExport(const fs::path& path, const Bytes& dat, const Bytes& banner) {
    // Arbitrary fixture keys exercise encryption without shipping any console keys.
    uint8_t key[16] = {0x12, 0x34};
    uint8_t iv[16] = {0x56, 0x78};
    env("FE10_WII_SD_KEY", "12340000000000000000000000000000");
    env("FE10_WII_SD_IV", "56780000000000000000000000000000");

    Bytes header(0xf0c0);
    put32(header.data(), 0x00010000);
    put32(header.data() + 4, 0x52464545);
    put32(header.data() + 8, bannerSize);
    std::copy(banner.begin(), banner.end(), header.begin() + 0x20);

    constexpr size_t fileHeader = 0xf140, fileData = fileHeader + 0x80;
    Bytes encrypted(fileData + datSize);
    size_t written = 0;
    check(CCCrypt(kCCEncrypt, kCCAlgorithmAES128, 0, key, sizeof key, iv, header.data(),
                  header.size(), encrypted.data(), header.size(), &written) == kCCSuccess &&
          written == header.size(), "encrypt fixture Wii header");
    std::memcpy(encrypted.data() + header.size() + 4, "Bk\0\1", 4);
    put32(encrypted.data() + header.size() + 12, 1);
    put32(encrypted.data() + fileHeader, 0x03adf17e);
    put32(encrypted.data() + fileHeader + 4, datSize);
    encrypted[fileHeader + 10] = 1;
    std::memcpy(encrypted.data() + fileHeader + 11, "FE10_US.dat", 11);
    std::memcpy(encrypted.data() + fileHeader + 0x50, iv, sizeof iv);
    check(CCCrypt(kCCEncrypt, kCCAlgorithmAES128, 0, key, sizeof key, iv, dat.data(), dat.size(),
                  encrypted.data() + fileData, dat.size(), &written) == kCCSuccess &&
          written == dat.size(), "encrypt fixture Wii save");

    write(path, encrypted);
    const auto source = readSource(path);
    check(source.err.empty() && source.dat == dat && source.banner == banner, "Wii SD export import preserves bytes");
    put32(encrypted.data() + fileHeader + 4, 0xfffffff0);
    write(path, encrypted);
    check(readSource(path).err.find("cut off") != std::string::npos, "reject oversized Wii entry length");
}
#endif

void run(const fs::path& base) {
    const auto nand = base / "nand";
    const auto local = nand / "title/00010000/52464545/data";
    const auto dolphin = base / "dolphin";
    const auto exports = base / "exports";
    fs::create_directories(exports);
    env("FE10_NAND_DIR", nand.string());
    env("FE10_USER_DIR", base.string());
    env("FE10_NAND_TEMPLATE", "");
    env("FE10_NO_SAVE_BACKUP", "1");
    env("FE10_WII_SD_KEY", "");
    env("FE10_WII_SD_IV", "");

    Bytes banner(bannerSize);
    std::memcpy(banner.data(), "WIBN", 4);
    Bytes dat(datSize, 0xff);
    std::fill_n(dat.begin(), systemSize, 0);
    std::memcpy(dat.data(), "FE10ASYS", 8);
    put32(dat.data() + 0x3b0, crc(banner.data(), banner.size()));
    checksum(dat.data(), systemSize);
    makeSlot(dat, 1, 7);
    makeSlot(dat, 7, 7);

    write(dolphin / "FE10_US.dat", dat);
    write(dolphin / "banner.bin", banner);
    const auto source = readSource(dolphin);
    check(source.full() && source.err.empty() && source.has(1) && !source.has(0), "Dolphin directory inspection");
    check(source.slotText(1).find("Battle Save") != std::string::npos, "battle save summary");

    auto badDat = dat;
    slot(badDat, 7)[0x80] ^= 1;
    write(base / "damaged" / "FE10_US.dat", badDat);
    check(importSaves(base / "damaged", -1, -1).starts_with('!'), "reject corrupt whole save");
    check(!fs::exists(local / "FE10_US.dat") && !fs::exists(local / "banner.bin"),
          "rejected import leaves scratch NAND empty");
    check(importSaves(source, 1, 0).starts_with('!'), "single slot needs initial local save");
    check(importSaves(source, 6, 0).starts_with('!'), "out-of-range source is rejected");

    std::string backup;
    check(importSaves(source, -1, -1, &backup).empty() && backup.empty(), "first import succeeds without backup");
    check(read(local / "FE10_US.dat") == dat && read(local / "banner.bin") == banner, "all saves import preserves bytes");

    const auto file = exports / fs::path(u8"slot-été.rdsave");
    check(!exportSlot(1, file, false).starts_with('!'), "Unicode slot export");
    const auto standalone = readSource(file);
    check(!standalone.full() && standalone.err.empty() && standalone.has(0) && standalone.rdSlot == 1, "slot export can be inspected");
    const auto slotBytes = read(file);
    check(exportSlot(1, file, false).starts_with('!') && read(file) == slotBytes, "duplicate slot export refuses overwrite");

    const auto backupRoot = base / "save_backups";
    write(backupRoot, {0});
    check(importSaves(standalone, 0, 3).starts_with('!'), "failed backup blocks import");
    check(read(local / "FE10_US.dat") == dat, "failed backup preserves local data");
    fs::remove(backupRoot);
    check(importSaves(standalone, 0, 3, &backup).empty() && !backup.empty(), "slot import makes a backup");
    check(read(backupRoot / fs::path(backup).filename() / "FE10_US.dat") == dat, "backup preserves prior bytes");
    const auto updated = localSaves();
    check(updated.err.empty() && updated.has(1) && updated.has(3), "slot import keeps source and destination");
    check(updated.save(3)[0x30] == 3 && updated.susp(3)[0x32] == 3, "slot import updates both headers and CRCs");
    check(std::equal(updated.dat.begin(), updated.dat.begin() + systemSize, dat.begin()), "slot import preserves system block");
    check(read(dolphin / "FE10_US.dat") == dat, "Dolphin source is unchanged");

    auto currentBanner = banner;
    currentBanner[4] = 1;
    auto currentDat = updated.dat;
    put32(currentDat.data() + 0x3b0, crc(currentBanner.data(), currentBanner.size()));
    checksum(currentDat.data(), systemSize);
    write(local / "banner.bin", currentBanner);
    write(local / "FE10_US.dat", currentDat);
    const auto backups = saveBackups();
    check(backups.size() == 1, "list automatic backups");
    const auto preview = previewRestore(backups.front());
    check(preview.err.empty() && preview.destination == local && preview.hasCurrentSave &&
          preview.source.dat == dat && preview.current.dat == currentDat,
          "restore preview shows source bytes, existing save and destination");
    check(preview.source.slotText(1).find("Battle Save") != std::string::npos, "restore preview describes save slots");
    check(!previewRestore(dolphin).err.empty(), "restore must be sourced from its own backup directory");

    auto newer = currentDat;
    makeSlot(newer, 3, 10);
    write(local / "FE10_US.dat", newer);
    check(restoreBackup(preview).find("current saves changed") != std::string::npos,
          "restore requires a fresh destination preview");
    check(read(local / "FE10_US.dat") == newer, "stale confirmation preserves the destination");
    write(local / "FE10_US.dat", currentDat);

    auto updatedBanner = banner;
    updatedBanner[4] = 2;
    write(backups.front() / "banner.bin", updatedBanner);
    check(!previewRestore(backups.front()).err.empty(), "restore rejects a mismatched banner");
    write(backups.front() / "banner.bin", banner);
    auto differentSource = dat;
    makeSlot(differentSource, 3, 10);
    write(backups.front() / "FE10_US.dat", differentSource);
    check(restoreBackup(preview).find("selected backup changed") != std::string::npos,
          "restore requires a fresh source preview");
    write(backups.front() / "FE10_US.dat", dat);

#ifndef _WIN32
    const auto linked = backupRoot / "symlink";
    fs::create_directory_symlink(dolphin, linked);
    check(saveBackups().size() == 1 && !previewRestore(linked).err.empty(), "backup directory symlinks are refused");
    fs::remove(linked);

    fs::remove(backups.front() / "banner.bin");
    fs::create_symlink(dolphin / "banner.bin", backups.front() / "banner.bin");
    check(!previewRestore(backups.front()).err.empty(), "backup file symlinks are refused");
    fs::remove(backups.front() / "banner.bin");
    write(backups.front() / "banner.bin", banner);

    fs::remove(local / "FE10_US.dat");
    fs::create_symlink(dolphin / "FE10_US.dat", local / "FE10_US.dat");
    check(!previewRestore(backups.front()).err.empty(), "restore does not write through a local save symlink");
    fs::remove(local / "FE10_US.dat");
    write(local / "FE10_US.dat", currentDat);

    const auto oldPermissions = fs::status(backupRoot).permissions();
    fs::permissions(backupRoot, fs::perms::owner_write, fs::perm_options::remove);
    const auto probe = backupRoot / "write-test";
    std::error_code ec;
    const bool couldWrite = fs::create_directory(probe, ec);
    const auto attempt = couldWrite ? std::string{} : restoreBackup(preview);
    fs::permissions(backupRoot, oldPermissions);
    if (!couldWrite) {
        check(attempt.find("could not be backed up") != std::string::npos, "failed backup blocks restore");
        check(read(local / "FE10_US.dat") == currentDat && read(local / "banner.bin") == currentBanner,
              "failed backup preserves current save and banner");
    } else {
        fs::remove(probe);
    }
#endif

    std::string beforeRestore;
    check(restoreBackup(preview, &beforeRestore).empty() && !beforeRestore.empty(), "restore creates a safety backup");
    check(read(local / "FE10_US.dat") == dat && read(local / "banner.bin") == banner,
          "restored save and banner are byte-for-byte identical");
    const fs::path safetyCopy(std::u8string(beforeRestore.begin(), beforeRestore.end()));
    check(read(safetyCopy / "FE10_US.dat") == currentDat &&
          read(safetyCopy / "banner.bin") == currentBanner, "safety backup contains the prior save and banner");
    check(read(backups.front() / "FE10_US.dat") == dat, "restoring keeps the selected backup");

    fs::remove_all(local);
    backup.clear();
    const auto emptyPreview = previewRestore(backups.front());
    check(emptyPreview.err.empty() && !emptyPreview.hasCurrentSave && !emptyPreview.hasCurrentBanner,
          "an empty destination can be previewed");
    check(restoreBackup(emptyPreview, &backup).empty() && backup.empty(), "restore to an empty destination");
    check(read(local / "FE10_US.dat") == dat && read(local / "banner.bin") == banner, "empty destination gets the original bytes");

    check(!exportAllToNewFolder(exports).starts_with('!'), "export all to a new folder");
    check(!exportAllToNewFolder(exports).starts_with('!'), "second export all to a different folder");
    int count = 0;
    for (const auto& entry : fs::directory_iterator(exports)) {
        if (!entry.is_directory()) continue;
        ++count;
        check(read(entry.path() / "FE10_US.dat") == dat, "whole export preserves current save bytes");
        check(read(entry.path() / "banner.bin") == banner, "whole export preserves banner bytes");
    }
    check(count == 2, "whole exports use distinct folders");


    auto alternate = source;
    alternate.banner[4] = 1;
    put32(alternate.dat.data() + 0x3b0, crc(alternate.banner.data(), alternate.banner.size()));
    checksum(alternate.dat.data(), systemSize);
    const auto localDat = local / "FE10_US.dat";
    fs::rename(localDat, base / "previous.dat");
    fs::create_directory(localDat); // The next import can replace the banner but cannot replace this directory.
    check(importSaves(alternate, -1, -1).starts_with('!'), "file replacement failure is reported");
    check(read(local / "banner.bin") == banner, "failed save file replacement restores the prior banner");
    fs::remove(localDat);
    fs::rename(base / "previous.dat", localDat);

#if defined(__APPLE__) || defined(_WIN32)
    write(base / "data.bin", Bytes(0xf140));
    check(readSource(base / "data.bin").err.find("SD key and IV") != std::string::npos, "Wii SD import explains missing keys");
#endif
#ifdef __APPLE__
    testWiiExport(base / "data.bin", dat, banner);
#endif
}
} // namespace

int main() {
    const auto base = fs::temp_directory_path() / ("fe10-save-manager-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    try {
        run(base);
        fs::remove_all(base);
    } catch (const std::exception& error) {
        std::cerr << "Save manager test failed: " << error.what() << '\n';
        fs::remove_all(base);
        return 1;
    }
}
