#include "channel.hpp"
#include <new>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace fe10::editor::rd {
bool Channel::open(const std::filesystem::path& dir, bool create) {
    reset();
    auto path = dir / "viewport";
    constexpr auto size = sizeof(Mailbox);
#ifdef _WIN32
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, create ? CREATE_NEW : OPEN_EXISTING, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER actual{};
    bool good = create || (GetFileSizeEx(file, &actual) && actual.QuadPart == size);
    HANDLE mapping = good ? CreateFileMappingW(file, nullptr, PAGE_READWRITE, 0, DWORD(size), nullptr) : nullptr;
    CloseHandle(file);
    if (!mapping) return false;
    auto ptr = MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, size);
    CloseHandle(mapping);
    if (!ptr) return false;
#else
    const int fd = ::open(path.c_str(), O_RDWR | O_NOFOLLOW | (create ? O_CREAT | O_EXCL : 0), 0600);
    if (fd < 0) return false;
    struct stat s{};
    bool good = create ? ftruncate(fd, size) == 0 :
                (fstat(fd, &s) == 0 && S_ISREG(s.st_mode) && s.st_size == off_t(size));
    auto ptr = good ? mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0) : MAP_FAILED;
    ::close(fd);
    if (ptr == MAP_FAILED) return false;
#endif
    view = create ? new(ptr) Mailbox : static_cast<Mailbox*>(ptr);
    if (view->version == protocol) return true;
    reset();
    return false;
}
void Channel::reset() {
    if (!view) return;
#ifdef _WIN32
    UnmapViewOfFile(view);
#else
    munmap(view, sizeof(Mailbox));
#endif
    view = nullptr;
}
} // namespace fe10::editor::rd
