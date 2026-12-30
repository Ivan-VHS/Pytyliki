#include "native_extension.h"

#include <stdio.h>

#if defined(_WIN32)
#define PYTYLIKI_EXPORT __declspec(dllexport)
#else
#define PYTYLIKI_EXPORT __attribute__((visibility("default")))
#endif

static int run_probe(const char *request_json, char *result_json, size_t result_capacity) {
    static const char expected[] = "{\"probe\":\"ok\"}";
    static const char result[] = "{\"status\":\"ok\",\"module\":\"native-fixture\"}";
    size_t index;
    if (request_json == NULL || result_json == NULL
        || result_capacity < sizeof result || sizeof expected - 1U != 14U) {
        return 1;
    }
    for (index = 0U; expected[index] != '\0'; ++index) {
        if (request_json[index] != expected[index]) return 2;
    }
    if (request_json[index] != '\0') return 2;
    (void)snprintf(result_json, result_capacity, "%s", result);
    return 0;
}

static const PytylikiNativeProbeApiV1 API = {
    PYTYLIKI_NATIVE_PROBE_ABI_VERSION,
    (uint32_t)sizeof(PytylikiNativeProbeApiV1),
    "native-fixture",
    run_probe,
    NULL
};

PYTYLIKI_EXPORT const PytylikiNativeProbeApiV1 *pytyliki_native_probe_v1(void) {
    return &API;
}
