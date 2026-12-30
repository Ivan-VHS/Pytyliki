#ifndef PYTYLIKI_NATIVE_EXTENSION_H
#define PYTYLIKI_NATIVE_EXTENSION_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_NATIVE_PROBE_ABI_VERSION 1U
#define PYTYLIKI_NATIVE_PROBE_ENTRYPOINT "pytyliki_native_probe_v1"

typedef struct {
    uint32_t abi_version;
    uint32_t struct_size;
    const char *module_id;
    int (*run_probe)(const char *request_json, char *result_json, size_t result_capacity);
    void (*shutdown)(void);
} PytylikiNativeProbeApiV1;

typedef struct {
    void *private_state;
    const PytylikiNativeProbeApiV1 *api;
} PytylikiNativeExtension;

int pytyliki_native_extension_available(void);
int pytyliki_native_extension_open(
    PytylikiNativeExtension *extension,
    const char *absolute_path,
    const char *expected_sha256,
    char *error,
    size_t error_capacity);
int pytyliki_native_extension_run(
    PytylikiNativeExtension *extension,
    const char *request_json,
    char *result_json,
    size_t result_capacity);
int pytyliki_native_extension_close(PytylikiNativeExtension *extension);

#ifdef __cplusplus
}
#endif

#endif
