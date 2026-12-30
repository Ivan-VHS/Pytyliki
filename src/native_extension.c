#include "native_extension.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PYTYLIKI_HAS_REAPER_NATIVE_MODULE
#define PYTYLIKI_HAS_REAPER_NATIVE_MODULE 0
#endif

#if PYTYLIKI_HAS_REAPER_NATIVE_MODULE
#include "reaper/native_module.h"

static void set_error(char *output, size_t capacity, const char *message) {
    if (output == NULL || capacity == 0U) return;
    (void)snprintf(output, capacity, "%s", message != NULL ? message : "");
}

static int valid_module_id(const char *value) {
    size_t length = 0U;
    if (value == NULL) return 0;
    while (value[length] != '\0') {
        const unsigned char ch = (unsigned char)value[length];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
              || (ch >= '0' && ch <= '9') || ch == '.' || ch == '_' || ch == '-')) {
            return 0;
        }
        if (++length > 127U) return 0;
    }
    return length != 0U;
}

int pytyliki_native_extension_available(void) {
    return 1;
}

int pytyliki_native_extension_open(
    PytylikiNativeExtension *extension,
    const char *absolute_path,
    const char *expected_sha256,
    char *error,
    size_t error_capacity) {
    ReaperNativeModule *module;
    void *symbol;
    const PytylikiNativeProbeApiV1 *api;
    typedef const PytylikiNativeProbeApiV1 *(*EntryPoint)(void);
    EntryPoint entrypoint = NULL;

    if (extension == NULL || extension->private_state != NULL || extension->api != NULL) {
        set_error(error, error_capacity, "extension state is invalid or already open");
        return 0;
    }
    module = (ReaperNativeModule *)calloc(1U, sizeof *module);
    if (module == NULL) {
        set_error(error, error_capacity, "cannot allocate native module state");
        return 0;
    }
    if (!reaper_native_module_open(module, absolute_path, expected_sha256, error, error_capacity)) {
        free(module);
        return 0;
    }
    symbol = reaper_native_module_symbol(
        module, PYTYLIKI_NATIVE_PROBE_ENTRYPOINT, error, error_capacity);
    if (symbol == NULL) {
        (void)reaper_native_module_close(module);
        free(module);
        return 0;
    }
    _Static_assert(sizeof symbol == sizeof entrypoint,
        "the host ABI requires compatible data and function pointer sizes");
    memcpy(&entrypoint, &symbol, sizeof entrypoint);
    api = entrypoint();
    if (api == NULL || api->abi_version != PYTYLIKI_NATIVE_PROBE_ABI_VERSION
        || api->struct_size < sizeof *api || !valid_module_id(api->module_id)
        || api->run_probe == NULL) {
        (void)reaper_native_module_close(module);
        free(module);
        set_error(error, error_capacity, "native probe module has an incompatible ABI descriptor");
        return 0;
    }

    extension->private_state = module;
    extension->api = api;
    set_error(error, error_capacity, "");
    return 1;
}

int pytyliki_native_extension_run(
    PytylikiNativeExtension *extension,
    const char *request_json,
    char *result_json,
    size_t result_capacity) {
    if (extension == NULL || extension->private_state == NULL || extension->api == NULL
        || request_json == NULL || result_json == NULL || result_capacity == 0U) {
        return 0;
    }
    result_json[0] = '\0';
    return extension->api->run_probe(request_json, result_json, result_capacity) == 0 ? 1 : 0;
}

int pytyliki_native_extension_close(PytylikiNativeExtension *extension) {
    ReaperNativeModule *module;
    int result;
    if (extension == NULL) return 0;
    if (extension->private_state == NULL) {
        extension->api = NULL;
        return 1;
    }
    module = (ReaperNativeModule *)extension->private_state;
    if (extension->api != NULL && extension->api->shutdown != NULL) {
        extension->api->shutdown();
    }
    result = reaper_native_module_close(module);
    if (result) {
        free(module);
        extension->private_state = NULL;
        extension->api = NULL;
    }
    return result;
}

#else

static void set_error(char *output, size_t capacity, const char *message) {
    if (output == NULL || capacity == 0U) return;
    (void)snprintf(output, capacity, "%s", message != NULL ? message : "");
}

int pytyliki_native_extension_available(void) {
    return 0;
}

int pytyliki_native_extension_open(
    PytylikiNativeExtension *extension,
    const char *absolute_path,
    const char *expected_sha256,
    char *error,
    size_t error_capacity) {
    (void)extension;
    (void)absolute_path;
    (void)expected_sha256;
    set_error(error, error_capacity,
        "native DLL loading requires a local Reaper checkout with reaper_native_module");
    return 0;
}

int pytyliki_native_extension_run(
    PytylikiNativeExtension *extension,
    const char *request_json,
    char *result_json,
    size_t result_capacity) {
    (void)extension;
    (void)request_json;
    if (result_json != NULL && result_capacity != 0U) result_json[0] = '\0';
    return 0;
}

int pytyliki_native_extension_close(PytylikiNativeExtension *extension) {
    if (extension == NULL) return 0;
    extension->private_state = NULL;
    extension->api = NULL;
    return 1;
}

#endif
