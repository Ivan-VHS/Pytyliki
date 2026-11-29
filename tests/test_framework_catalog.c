#include "framework_catalog.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    size_t index;
    FILE *output;
    char buffer[4096];
    size_t length;

    assert(pl_framework_catalog_count() == PL_FRAMEWORK_CATALOG_LIMIT);
    assert(pl_framework_catalog_count() == 43u);
    assert(pl_framework_catalog_validate() == 1);
    assert(pl_framework_catalog_at(PL_FRAMEWORK_CATALOG_LIMIT) == NULL);
    assert(pl_framework_catalog_find(NULL) == NULL);
    assert(pl_framework_catalog_find("") == NULL);
    assert(pl_framework_catalog_find("missing.framework") == NULL);
    assert(strcmp(pl_framework_status_name(PL_FRAMEWORK_IMPLEMENTED),
                  "implemented") == 0);
    assert(strcmp(pl_framework_status_name((pl_framework_status)99),
                  "unknown") == 0);

    for (index = 0u; index < pl_framework_catalog_count(); ++index) {
        const pl_framework_descriptor *item =
            pl_framework_catalog_at(index);
        size_t other;

        assert(item != NULL);
        assert(item->id[0] != '\0');
        assert(item->name[0] != '\0');
        assert(pl_framework_catalog_find(item->id) == item);
        for (other = 0u; other < index; ++other) {
            assert(strcmp(item->id,
                          pl_framework_catalog_at(other)->id) != 0);
        }
    }

    assert(pl_framework_catalog_find("processor.inventory") != NULL);
    assert(pl_framework_catalog_find("catalog.framework-capability-graph") != NULL);
    assert(pl_framework_catalog_find("science.atomic-quantum-simulator")->status ==
           PL_FRAMEWORK_IMPLEMENTED);
    assert(pl_framework_catalog_find("audio.dsp-native-engine")->status ==
           PL_FRAMEWORK_PEER);

    output = tmpfile();
    assert(output != NULL);
    assert(pl_framework_catalog_write_json(output) == 1);
    assert(fflush(output) == 0);
    assert(fseek(output, 0L, SEEK_SET) == 0);
    length = fread(buffer, 1u, sizeof(buffer) - 1u, output);
    buffer[length] = '\0';
    assert(strstr(buffer, "pytyliki.framework-catalog.v1") != NULL);
    assert(strstr(buffer, "\"count\": 43") != NULL);
    assert(strstr(buffer, "\"processor.inventory\"") != NULL);
    assert(fclose(output) == 0);

    return 0;
}
