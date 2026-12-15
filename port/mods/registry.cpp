// Versioned service registry (fe10/svc.h).
#include "fe10/svc.h"

#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {
struct Record {
    std::string id;
    const Fe10ServiceHeader* service;
};
std::mutex gMutex;
std::vector<Record> gServices;

bool valid_id(const char* id) {
    if (!id) return false;
    const size_t length = strlen(id);
    if (length < 1 || length > 63) return false;
    for (const char* c = id; *c; ++c)
        if (!((*c >= 'a' && *c <= 'z') || (*c >= '0' && *c <= '9') || *c == '.' || *c == '_' || *c == '-')) return false;
    return true;
}
} // namespace

extern "C" {

Fe10Result fe10_service_register(const char* id, const Fe10ServiceHeader* service) {
    if (!valid_id(id) || !service || service->size < sizeof(Fe10ServiceHeader)) return FE10_INVALID_ARGUMENT;
    std::lock_guard<std::mutex> lock(gMutex);
    for (const auto& record : gServices)
        if (record.id == id && record.service->major == service->major) return FE10_ERROR;
    gServices.push_back({id, service});
    return FE10_OK;
}

const Fe10ServiceHeader* fe10_service_find(const char* id, uint16_t major, uint16_t minMinor) {
    if (!id) return nullptr;
    std::lock_guard<std::mutex> lock(gMutex);
    for (const auto& record : gServices)
        if (record.id == id && record.service->major == major && record.service->minor >= minMinor)
            return record.service;
    return nullptr;
}

} // extern "C"
