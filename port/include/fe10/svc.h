/* Versioned service registry and the generic services of the mod platform
   (docs/port/SERVICES.md). Implementation: port/mods/registry.cpp, port/mods/services.cpp.

   A service is a C struct of function pointers that starts with a Fe10ServiceHeader. It is
   published under an ID ("fe10.log") with a major and a minor version:
     - a new major version is a different service; both can be registered side by side;
     - a new minor version only appends fields. A user that asked for minor N may call every
       field up to N; newer fields need FE10_SERVICE_HAS.
   The script runtime (port/mods/luau_runtime.cpp) reaches the port only through these
   structs, so the same contract can later serve native mods.

   Every call that acts for a mod takes its Fe10Mod. Calls are made on the game thread. */
#ifndef FE10_SVC_H
#define FE10_SVC_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Fe10Mod Fe10Mod; /* one loaded script mod (port/mods/script_mod.hpp) */

typedef enum Fe10Result {
    FE10_OK = 0,
    FE10_ERROR,            /* the operation failed (I/O, full table) */
    FE10_UNAVAILABLE,      /* not possible for this mod or in this build */
    FE10_INVALID_ARGUMENT, /* a name, path, type or size the service refuses */
    FE10_NOT_FOUND,
} Fe10Result;

typedef struct Fe10ServiceHeader {
    uint32_t size; /* sizeof the service struct as its provider built it */
    uint16_t major, minor;
} Fe10ServiceHeader;

#define FE10_SERVICE_HEADER(type, major, minor) {(uint32_t)sizeof(type), (major), (minor)}
/* whether the provider's struct is new enough to hold `field` */
#define FE10_SERVICE_HAS(service, type, field) \
    ((service) && offsetof(type, field) + sizeof(((type*)0)->field) <= ((const Fe10ServiceHeader*)(service))->size)

/* The service must stay valid for the life of the process. FE10_INVALID_ARGUMENT for a bad
   ID (1 to 63 of a-z 0-9 . _ -) or a header smaller than itself; FE10_ERROR when the same
   ID and major version is registered already. */
Fe10Result fe10_service_register(const char* id, const Fe10ServiceHeader* service);
/* The service `id` with exactly this major version and at least this minor one, or NULL. */
const Fe10ServiceHeader* fe10_service_find(const char* id, uint16_t major, uint16_t minMinor);
/* Registers the services of this header once (the script runtime calls it). */
void fe10_services_init(void);

/* Receives the bytes of a read. `data` is only valid during the call. */
typedef void (*Fe10ByteSink)(void* user, const uint8_t* data, size_t size);

/* ---- fe10.log 1.0 ---- */
enum { FE10_LOG_DEBUG = 0, FE10_LOG_INFO = 1, FE10_LOG_WARN = 2, FE10_LOG_ERROR = 3 };
typedef struct Fe10LogService {
    Fe10ServiceHeader header;
    /* One line on stderr, prefixed with the mod's folder ID. Long text is cut. */
    void (*write)(Fe10Mod* mod, int level, const char* text);
} Fe10LogService;
#define FE10_LOG_SERVICE "fe10.log"

/* ---- fe10.host 1.0 ---- */
typedef struct Fe10HostService {
    Fe10ServiceHeader header;
    const char* (*port_version)(void);
    /* the mod's folder ID, package ID, display name and version; valid while the mod is loaded */
    const char* (*mod_folder)(Fe10Mod* mod);
    const char* (*mod_id)(Fe10Mod* mod);
    const char* (*mod_name)(Fe10Mod* mod);
    const char* (*mod_version)(Fe10Mod* mod);
    /* Stops the mod: its buffers are removed and none of its callbacks runs again. */
    void (*fail)(Fe10Mod* mod, const char* message);
} Fe10HostService;
#define FE10_HOST_SERVICE "fe10.host"

/* ---- fe10.config 1.0: typed settings of a mod, kept in settings.ini ----
   Key "mod-config.<folder>.<name>". The launcher and the game read the same file. */
enum { FE10_CONFIG_BOOL = 0, FE10_CONFIG_INT = 1, FE10_CONFIG_FLOAT = 2, FE10_CONFIG_STRING = 3 };
typedef struct Fe10ConfigValue {
    int type;
    int boolean;
    int64_t integer;
    double number;
    const char* string; /* from get: valid until this thread's next call into the service */
} Fe10ConfigValue;
typedef struct Fe10ConfigService {
    Fe10ServiceHeader header;
    /* Declares a setting and its default. `name`: 1 to 64 of A-Z a-z 0-9 _ -. Declaring a
       name again with the same type is allowed and replaces the default. */
    Fe10Result (*declare)(Fe10Mod* mod, const char* name, const Fe10ConfigValue* fallback);
    /* The stored value when it parses as the declared type, else the default. */
    Fe10Result (*get)(Fe10Mod* mod, const char* name, Fe10ConfigValue* out);
    /* The type must be the declared one. Strings: at most 1024 bytes, no control characters,
       no space at either end and no " ;" (settings.ini would not give the same text back). */
    Fe10Result (*set)(Fe10Mod* mod, const char* name, const Fe10ConfigValue* value);
} Fe10ConfigService;
#define FE10_CONFIG_SERVICE "fe10.config"

/* ---- fe10.vfs 1.0: the game's files (fe10/vfs.hpp) and the mod's own resources ---- */
typedef struct Fe10VfsService {
    Fe10ServiceHeader header;
    int (*exists)(Fe10Mod* mod, const char* discPath);
    /* Current data of a disc path (buffers and mods applied), or with `original` the disc's
       own file. Files above 256 MiB are refused. */
    Fe10Result (*read)(Fe10Mod* mod, const char* discPath, int original, Fe10ByteSink sink, void* user);
    /* Replaces or adds a file in memory (the data is copied). The buffer belongs to the mod
       and is removed when the mod stops (a stopped mod gets FE10_UNAVAILABLE). A later
       buffer on the same path wins; removing it does not bring an earlier mod's buffer back. */
    Fe10Result (*add_buffer)(Fe10Mod* mod, const char* discPath, const uint8_t* data, size_t size);
    /* Removes a buffer this mod added. */
    Fe10Result (*remove_buffer)(Fe10Mod* mod, const char* discPath);
    /* A file of the mod's res/ folder, at most 64 MiB. `path` is relative, with '/' and no
       "." or ".." parts. */
    Fe10Result (*read_resource)(Fe10Mod* mod, const char* path, Fe10ByteSink sink, void* user);
} Fe10VfsService;
#define FE10_VFS_SERVICE "fe10.vfs"

/* ---- fe10.storage 1.0: files a mod keeps between sessions ----
   <user dir>/mod-data/<folder>/<name>. `name`: 1 to 64 of A-Z a-z 0-9 . _ -, not starting
   with '.' or ending with one, and not a Windows device name (NUL, COM1, ...). At most
   16 MiB per file and 64 files per mod. Not tied to a save slot. A stopped mod cannot write
   (FE10_UNAVAILABLE). */
typedef struct Fe10StorageService {
    Fe10ServiceHeader header;
    Fe10Result (*read)(Fe10Mod* mod, const char* name, Fe10ByteSink sink, void* user);
    Fe10Result (*write)(Fe10Mod* mod, const char* name, const uint8_t* data, size_t size);
    Fe10Result (*remove)(Fe10Mod* mod, const char* name);
} Fe10StorageService;
#define FE10_STORAGE_SERVICE "fe10.storage"

#ifdef __cplusplus
}
#endif

#endif
