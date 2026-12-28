#include "json_output.h"

#include <stddef.h>
#include <float.h>

int pl_json_write_string(FILE *output, const char *value)
{
    const unsigned char *cursor = (const unsigned char *)(value != NULL ? value : "");

    if (output == NULL || fputc('"', output) == EOF) {
        return 0;
    }

    while (*cursor != '\0') {
        const unsigned char byte = *cursor++;
        const char *escape = NULL;

        switch (byte) {
        case '"':  escape = "\\\""; break;
        case '\\': escape = "\\\\"; break;
        case '\b': escape = "\\b"; break;
        case '\f': escape = "\\f"; break;
        case '\n': escape = "\\n"; break;
        case '\r': escape = "\\r"; break;
        case '\t': escape = "\\t"; break;
        default:
            if (byte < 0x20u) {
                if (fprintf(output, "\\u%04x", (unsigned)byte) < 0) {
                    return 0;
                }
            } else if (fputc((int)byte, output) == EOF) {
                return 0;
            }
            break;
        }

        if (escape != NULL && fputs(escape, output) == EOF) {
            return 0;
        }
    }

    return fputc('"', output) != EOF;
}

static int write_double(FILE *output, double value)
{
    if (value != value || value > DBL_MAX || value < -DBL_MAX)
        return fputs("null", output) != EOF;
    return fprintf(output, "%.9g", value) >= 0;
}

int pl_json_write_report(
    FILE *output,
    const pl_cpu_info *cpu,
    const pl_benchmark *benchmark,
    const pl_analysis *analysis)
{
    if (output == NULL || cpu == NULL || benchmark == NULL || analysis == NULL)
        return 0;

    if (fputs("{\"schema\":\"pytyliki.processor-report.v1\",\"profile\":{\"vendor\":", output) == EOF
        || !pl_json_write_string(output, cpu->vendor)
        || fputs(",\"model\":", output) == EOF
        || !pl_json_write_string(output, cpu->model)
        || fprintf(output,
            ",\"logical_processors\":%u,\"family\":%u,\"model_id\":%u},"
            "\"benchmark\":{\"iterations\":%llu,\"elapsed_ms\":",
            cpu->logical_cpus, cpu->family, cpu->model_id,
            (unsigned long long)benchmark->iterations) < 0
        || !write_double(output, benchmark->elapsed_ms)
        || fputs(",\"score\":", output) == EOF
        || !write_double(output, benchmark->score)
        || fprintf(output,
            "},\"analysis\":{\"files_scanned\":%u,\"findings\":%u,"
            "\"read_errors\":%u}}",
            analysis->files_scanned, analysis->findings, analysis->read_errors) < 0) {
        return 0;
    }
    return !ferror(output);
}

int pl_write_json(
    const char *path,
    const pl_cpu_info *cpu,
    const pl_benchmark *benchmark,
    const pl_analysis *analysis)
{
    FILE *output = NULL;
    int write_ok;
    int close_status;

    if (path == NULL || path[0] == '\0'
        || cpu == NULL || benchmark == NULL || analysis == NULL)
        return -1;

#if defined(_MSC_VER)
    if (fopen_s(&output, path, "wb") != 0 || output == NULL) return -1;
#else
    output = fopen(path, "wb");
    if (output == NULL) return -1;
#endif

    write_ok = pl_json_write_report(output, cpu, benchmark, analysis);
    close_status = fclose(output);
    return write_ok && close_status == 0 ? 0 : -1;
}
