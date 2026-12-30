#include "native_extension.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(PYTYLIKI_TEST_WITH_REAPER)
#include "reaper/sha256.h"

static int file_sha256(const char *path, char output[65]) {
    FILE *file = fopen(path, "rb");
    ReaperSha256Context digest;
    unsigned char buffer[8192];
    size_t count;
    if (file == NULL) return 0;
    reaper_sha256_init(&digest);
    while ((count = fread(buffer, 1U, sizeof buffer, file)) != 0U) {
        if (!reaper_sha256_update(&digest, buffer, count)) {
            fclose(file);
            return 0;
        }
    }
    if (ferror(file)) {
        fclose(file);
        return 0;
    }
    fclose(file);
    {
        unsigned char bytes[32];
        reaper_sha256_final(&digest, bytes);
        reaper_sha256_hex(bytes, output);
    }
    return 1;
}
#endif

static void require(int condition, const char *message) {
    if (!condition) {
        fprintf(stderr, "FAILED: %s\n", message);
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char **argv) {
    PytylikiNativeExtension extension = {0};
    char error[256] = {0};

#if defined(PYTYLIKI_TEST_WITH_REAPER)
    char digest[65] = {0};
    char result[256] = {0};
    require(argc == 2, "Reaper-backed test requires the built fixture path");
    require(pytyliki_native_extension_available(),
            "native probe loader should be available when Reaper target is linked");
    require(file_sha256(argv[1], digest), "fixture SHA-256 should be readable");
    require(!pytyliki_native_extension_open(&extension, argv[1],
        "0000000000000000000000000000000000000000000000000000000000000000",
        error, sizeof error), "incorrect native probe pin must be rejected");
    require(extension.private_state == NULL && extension.api == NULL,
            "failed native probe load must not publish partial state");
    require(pytyliki_native_extension_open(&extension, argv[1],
        digest, error, sizeof error), "correctly pinned native probe should load");
    require(extension.api != NULL
            && strcmp(extension.api->module_id, "native-fixture") == 0,
            "loaded probe must expose the declared module ID");
    require(pytyliki_native_extension_run(&extension, "{\"probe\":\"ok\"}",
        result, sizeof result), "probe callback should execute");
    require(strcmp(result, "{\"status\":\"ok\",\"module\":\"native-fixture\"}") == 0,
            "probe callback result should be preserved");
    require(!pytyliki_native_extension_run(&extension, "{\"probe\":\"wrong\"}",
        result, sizeof result), "invalid probe request should fail");
    require(pytyliki_native_extension_close(&extension), "native probe should unload");
    require(extension.private_state == NULL && extension.api == NULL,
            "unload should clear the extension state");
#else
    (void)argc;
    (void)argv;
    require(!pytyliki_native_extension_available(),
            "standalone build must not advertise a missing Reaper DLL loader");
    require(!pytyliki_native_extension_open(&extension, "/not/loaded.dll",
        "0000000000000000000000000000000000000000000000000000000000000000",
        error, sizeof error), "standalone build must reject native module loading");
    require(strstr(error, "Reaper") != NULL,
            "standalone failure should explain the optional Reaper dependency");
    require(extension.private_state == NULL && extension.api == NULL,
            "standalone rejection must not mutate extension state");
#endif

    puts("Pytyliki native extension tests passed.");
    return 0;
}
