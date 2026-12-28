#define _POSIX_C_SOURCE 200809L

#include <pytyliki/duck_system_tools.h>

#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__linux__)
#include <dirent.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/utsname.h>
#include <unistd.h>
#endif

typedef pl_duck_system_tools_status_v1 tool_status;
typedef tool_status (*tool_handler)(const pl_duck_system_tools_writer_v1 *,
                                    pl_duck_system_tools_report_v1 *);

typedef struct native_tool {
    pl_duck_system_tool_descriptor_v1 descriptor;
    tool_handler handler;
} native_tool;

#define READ_DESCRIPTOR(id_, name_, domain_, capability_, operation_, fn_) \
    { { PL_DUCK_SYSTEM_TOOLS_ABI_V1, (id_), (name_), (domain_), \
        (capability_), (operation_), PL_DUCK_SYSTEM_TOOL_EFFECT_READ, \
        PL_DUCK_SYSTEM_TOOL_TARGET_LINUX, "bootstrap-host-probe" }, (fn_) }

static tool_status process_registry(const pl_duck_system_tools_writer_v1 *,
                                     pl_duck_system_tools_report_v1 *);
static tool_status process_descriptor_table(const pl_duck_system_tools_writer_v1 *,
                                            pl_duck_system_tools_report_v1 *);
static tool_status scheduler_run_queue(const pl_duck_system_tools_writer_v1 *,
                                       pl_duck_system_tools_report_v1 *);
static tool_status scheduler_cpu_topology(const pl_duck_system_tools_writer_v1 *,
                                          pl_duck_system_tools_report_v1 *);
static tool_status memory_virtual_map(const pl_duck_system_tools_writer_v1 *,
                                     pl_duck_system_tools_report_v1 *);
static tool_status filesystem_mount_table(const pl_duck_system_tools_writer_v1 *,
                                          pl_duck_system_tools_report_v1 *);
static tool_status storage_block_devices(const pl_duck_system_tools_writer_v1 *,
                                         pl_duck_system_tools_report_v1 *);
static tool_status network_interface(const pl_duck_system_tools_writer_v1 *,
                                     pl_duck_system_tools_report_v1 *);
static tool_status network_route(const pl_duck_system_tools_writer_v1 *,
                                 pl_duck_system_tools_report_v1 *);
static tool_status network_socket_table(const pl_duck_system_tools_writer_v1 *,
                                        pl_duck_system_tools_report_v1 *);
static tool_status identity_user_account(const pl_duck_system_tools_writer_v1 *,
                                         pl_duck_system_tools_report_v1 *);
static tool_status diagnostics_system_snapshot(const pl_duck_system_tools_writer_v1 *,
                                               pl_duck_system_tools_report_v1 *);
static tool_status locale_clock_source(const pl_duck_system_tools_writer_v1 *,
                                       pl_duck_system_tools_report_v1 *);
static tool_status locale_monotonic_clock(const pl_duck_system_tools_writer_v1 *,
                                          pl_duck_system_tools_report_v1 *);

static const native_tool tools[] = {
    READ_DESCRIPTOR("DKSYS-0025", "process-registry-inspect", "process",
                    "system.process.read", "procfs-visible-process-count", process_registry),
    READ_DESCRIPTOR("DKSYS-0041", "process-descriptor-table-inspect", "process",
                    "system.process.read", "current-process-descriptor-count", process_descriptor_table),
    READ_DESCRIPTOR("DKSYS-0057", "scheduler-run-queue-inspect", "scheduler",
                    "system.scheduler.read", "procfs-load-and-runnable-count", scheduler_run_queue),
    READ_DESCRIPTOR("DKSYS-0063", "scheduler-cpu-topology-inspect", "scheduler",
                    "system.scheduler.read", "sysfs-online-cpu-list", scheduler_cpu_topology),
    READ_DESCRIPTOR("DKSYS-0085", "memory-virtual-map-inspect", "memory",
                    "system.memory.read", "current-process-virtual-map-summary", memory_virtual_map),
    READ_DESCRIPTOR("DKSYS-0109", "filesystem-mount-table-inspect", "filesystem",
                    "system.filesystem.read", "procfs-mount-count", filesystem_mount_table),
    READ_DESCRIPTOR("DKSYS-0141", "storage-block-devices-inspect", "storage",
                    "system.storage.read", "sysfs-block-device-inventory", storage_block_devices),
    READ_DESCRIPTOR("DKSYS-0199", "network-interface-inspect", "network",
                    "system.network.read", "sysfs-network-interface-inventory", network_interface),
    READ_DESCRIPTOR("DKSYS-0203", "network-route-inspect", "network",
                    "system.network.read", "procfs-route-count", network_route),
    READ_DESCRIPTOR("DKSYS-0209", "network-socket-table-inspect", "network",
                    "system.network.read", "procfs-socket-state-counts", network_socket_table),
    READ_DESCRIPTOR("DKSYS-0265", "identity-user-account-inspect", "identity",
                    "system.identity.read", "current-process-identity", identity_user_account),
    READ_DESCRIPTOR("DKSYS-0361", "diagnostics-system-snapshot-inspect", "diagnostics",
                    "system.diagnostics.read", "bounded-host-system-snapshot", diagnostics_system_snapshot),
    READ_DESCRIPTOR("DKSYS-0531", "locale-clock-source-inspect", "locale",
                    "system.locale.read", "monotonic-clock-resolution", locale_clock_source),
    READ_DESCRIPTOR("DKSYS-0533", "locale-monotonic-clock-inspect", "locale",
                    "system.locale.read", "monotonic-clock-sample", locale_monotonic_clock)
};

typedef struct bounded_output {
    const pl_duck_system_tools_writer_v1 *destination;
    size_t bytes_written;
} bounded_output;

static size_t bounded_write(void *context, const char *bytes, size_t length) {
    bounded_output *bounded = (bounded_output *)context;
    size_t accepted;
    if (bounded == NULL || bounded->destination == NULL ||
        bounded->destination->write == NULL || bytes == NULL ||
        bounded->bytes_written > PL_DUCK_SYSTEM_TOOLS_MAX_OUTPUT_BYTES ||
        length > PL_DUCK_SYSTEM_TOOLS_MAX_OUTPUT_BYTES - bounded->bytes_written)
        return SIZE_MAX;
    accepted = bounded->destination->write(
        bounded->destination->context, bytes, length);
    if (accepted == SIZE_MAX || accepted != length) return SIZE_MAX;
    bounded->bytes_written += accepted;
    return accepted;
}

static tool_status write_bytes(const pl_duck_system_tools_writer_v1 *writer,
                               const char *bytes, size_t length) {
    size_t written;
    if (writer == NULL || writer->write == NULL || bytes == NULL)
        return PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT;
    written = writer->write(writer->context, bytes, length);
    if (written == SIZE_MAX || written != length)
        return PL_DUCK_SYSTEM_TOOLS_OUTPUT_ERROR;
    return PL_DUCK_SYSTEM_TOOLS_OK;
}

static tool_status write_format(const pl_duck_system_tools_writer_v1 *writer,
                                const char *format, ...) {
    char buffer[1024];
    int length;
    va_list arguments;
    va_start(arguments, format);
    length = vsnprintf(buffer, sizeof(buffer), format, arguments);
    va_end(arguments);
    if (length < 0 || (size_t)length >= sizeof(buffer))
        return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
    return write_bytes(writer, buffer, (size_t)length);
}

static tool_status write_json_string(const pl_duck_system_tools_writer_v1 *writer,
                                     const char *value) {
    char escaped[256];
    size_t input_index = 0u;
    size_t output_index = 0u;
    if (value == NULL) return PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT;
    escaped[output_index++] = '"';
    while (value[input_index] != '\0') {
        unsigned char byte = (unsigned char)value[input_index++];
        const char *replacement = NULL;
        switch (byte) {
        case '"': replacement = "\\\""; break;
        case '\\': replacement = "\\\\"; break;
        case '\b': replacement = "\\b"; break;
        case '\f': replacement = "\\f"; break;
        case '\n': replacement = "\\n"; break;
        case '\r': replacement = "\\r"; break;
        case '\t': replacement = "\\t"; break;
        default: break;
        }
        if (replacement != NULL) {
            size_t length = strlen(replacement);
            if (length > sizeof(escaped) - output_index - 2u)
                return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
            memcpy(escaped + output_index, replacement, length);
            output_index += length;
        } else {
            if (byte < 0x20u || output_index >= sizeof(escaped) - 2u)
                return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
            escaped[output_index++] = (char)byte;
        }
    }
    escaped[output_index++] = '"';
    return write_bytes(writer, escaped, output_index);
}

static void report_init(pl_duck_system_tools_report_v1 *report) {
    if (report == NULL) return;
    memset(report, 0, sizeof(*report));
    report->struct_size = (uint32_t)sizeof(*report);
}

static tool_status finish_report(pl_duck_system_tools_report_v1 *report,
                                 tool_status status) {
    if (report != NULL) report->status = (uint32_t)status;
    return status;
}

#if defined(__linux__)
static int read_small_file(const char *path, char *buffer, size_t capacity,
                           size_t *length_out) {
    FILE *stream;
    size_t length;
    int extra;
    if (path == NULL || buffer == NULL || capacity < 2u || length_out == NULL)
        return 0;
    stream = fopen(path, "rb");
    if (stream == NULL) return 0;
    length = fread(buffer, 1u, capacity - 1u, stream);
    if (ferror(stream)) {
        (void)fclose(stream);
        return 0;
    }
    extra = fgetc(stream);
    if (fclose(stream) != 0 || extra != EOF) return 0;
    buffer[length] = '\0';
    *length_out = length;
    return 1;
}

static int is_decimal_name(const char *name) {
    const unsigned char *cursor = (const unsigned char *)name;
    if (cursor == NULL || *cursor == '\0') return 0;
    while (*cursor != '\0') {
        if (*cursor < (unsigned char)'0' || *cursor > (unsigned char)'9')
            return 0;
        ++cursor;
    }
    return 1;
}

static tool_status count_directory_entries(const char *path, int numeric_only,
                                           int exclude_directory_fd,
                                           uint32_t *count_out) {
    DIR *directory;
    struct dirent *entry;
    uint32_t count = 0u;
    if (path == NULL || count_out == NULL) return PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT;
    directory = opendir(path);
    if (directory == NULL) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    while ((entry = readdir(directory)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        if (numeric_only && !is_decimal_name(entry->d_name)) continue;
        if (exclude_directory_fd && is_decimal_name(entry->d_name)) {
            char *end = NULL;
            unsigned long descriptor_number;
            errno = 0;
            descriptor_number = strtoul(entry->d_name, &end, 10);
            if (errno == 0 && end != entry->d_name && *end == '\0' &&
                descriptor_number == (unsigned long)dirfd(directory))
                continue;
        }
        if (count >= UINT32_C(65536)) {
            (void)closedir(directory);
            return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
        }
        ++count;
    }
    if (closedir(directory) != 0) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    *count_out = count;
    return PL_DUCK_SYSTEM_TOOLS_OK;
}

static tool_status count_file_rows(const char *path, int skip_header,
                                   uint32_t *count_out) {
    FILE *stream;
    char line[4096];
    uint32_t count = 0u;
    int first = 1;
    if (path == NULL || count_out == NULL) return PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT;
    stream = fopen(path, "rb");
    if (stream == NULL) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    while (fgets(line, sizeof(line), stream) != NULL) {
        if (first && skip_header) {
            first = 0;
            continue;
        }
        first = 0;
        if (line[0] != '\0' && line[0] != '\n' && line[0] != '\r') {
            if (count >= UINT32_C(65536)) {
                (void)fclose(stream);
                return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
            }
            ++count;
        }
    }
    {
        int failed = ferror(stream);
        if (fclose(stream) != 0) failed = 1;
        if (failed) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    }
    *count_out = count;
    return PL_DUCK_SYSTEM_TOOLS_OK;
}

static int parse_cpu_list_count(const char *text, uint32_t *count_out) {
    const char *cursor = text;
    uint64_t total = 0u;
    if (text == NULL || count_out == NULL || *text == '\0') return 0;
    while (*cursor != '\0' && *cursor != '\n') {
        char *end = NULL;
        unsigned long first;
        unsigned long last;
        errno = 0;
        first = strtoul(cursor, &end, 10);
        if (errno != 0 || end == cursor || first > UINT32_MAX) return 0;
        cursor = end;
        last = first;
        if (*cursor == '-') {
            ++cursor;
            errno = 0;
            last = strtoul(cursor, &end, 10);
            if (errno != 0 || end == cursor || last > UINT32_MAX || last < first)
                return 0;
            cursor = end;
        }
        total += (uint64_t)last - (uint64_t)first + UINT64_C(1);
        if (total > UINT32_MAX) return 0;
        if (*cursor == ',') {
            ++cursor;
            if (*cursor == '\0' || *cursor == '\n') return 0;
        } else if (*cursor != '\0' && *cursor != '\n') {
            return 0;
        }
    }
    *count_out = (uint32_t)total;
    return total != 0u;
}

static tool_status count_procfs_socket_rows(const char *path,
                                            uint32_t *count_out) {
    return count_file_rows(path, 1, count_out);
}
#endif

#if defined(__linux__)
static tool_status process_registry(const pl_duck_system_tools_writer_v1 *writer,
                                    pl_duck_system_tools_report_v1 *report) {
    uint32_t count = 0u;
    tool_status status = count_directory_entries("/proc", 1, 0, &count);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0025\",\"visible_process_count\":%" PRIu32 ",\"scope\":\"procfs-visible\"}\n",
        count);
}

static tool_status process_descriptor_table(const pl_duck_system_tools_writer_v1 *writer,
                                            pl_duck_system_tools_report_v1 *report) {
    uint32_t count = 0u;
    tool_status status = count_directory_entries("/proc/self/fd", 1, 1, &count);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0041\",\"current_process_descriptor_count\":%" PRIu32 "}\n",
        count);
}

static tool_status scheduler_run_queue(const pl_duck_system_tools_writer_v1 *writer,
                                       pl_duck_system_tools_report_v1 *report) {
    char buffer[256];
    size_t length = 0u;
    double one, five, fifteen;
    unsigned runnable, total;
    unsigned long last_pid;
    if (!read_small_file("/proc/loadavg", buffer, sizeof(buffer), &length))
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    (void)length;
    if (sscanf(buffer, "%lf %lf %lf %u/%u %lu", &one, &five, &fifteen,
               &runnable, &total, &last_pid) != 6)
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    (void)last_pid;
    if (runnable > total) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) {
        report->records_observed = total;
        report->value_a = runnable;
        report->value_b = total;
    }
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0057\",\"load_1m\":%.3f,\"load_5m\":%.3f,\"load_15m\":%.3f,\"runnable\":%u,\"total\":%u}\n",
        one, five, fifteen, runnable, total);
}

static tool_status scheduler_cpu_topology(const pl_duck_system_tools_writer_v1 *writer,
                                          pl_duck_system_tools_report_v1 *report) {
    char buffer[256];
    size_t length = 0u;
    uint32_t count = 0u;
    if (!read_small_file("/sys/devices/system/cpu/online", buffer,
                         sizeof(buffer), &length))
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (!parse_cpu_list_count(buffer, &count)) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    while (length > 0u && (buffer[length - 1u] == '\n' || buffer[length - 1u] == '\r'))
        buffer[--length] = '\0';
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0063\",\"online_cpu_count\":%" PRIu32 ",\"online_cpu_list\":\"%.*s\"}\n",
        count, (int)(length > 160u ? 160u : length), buffer);
}

static tool_status memory_virtual_map(const pl_duck_system_tools_writer_v1 *writer,
                                      pl_duck_system_tools_report_v1 *report) {
    FILE *stream = fopen("/proc/self/maps", "rb");
    char line[4096];
    uint32_t count = 0u;
    uint64_t total_bytes = 0u;
    if (stream == NULL) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    while (fgets(line, sizeof(line), stream) != NULL) {
        unsigned long long first, last;
        if (sscanf(line, "%llx-%llx", &first, &last) != 2 || last < first) {
            (void)fclose(stream);
            return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
        }
        if (UINT64_MAX - total_bytes < (uint64_t)(last - first)) {
            (void)fclose(stream);
            return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
        }
        total_bytes += (uint64_t)(last - first);
        if (count == UINT32_MAX) {
            (void)fclose(stream);
            return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
        }
        ++count;
    }
    {
        int failed = ferror(stream);
        if (fclose(stream) != 0) failed = 1;
        if (failed) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    }
    if (report != NULL) {
        report->records_observed = count;
        report->value_a = total_bytes;
    }
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0085\",\"mapping_count\":%" PRIu32 ",\"mapped_virtual_bytes\":%" PRIu64 ",\"scope\":\"current-process\"}\n",
        count, total_bytes);
}

static tool_status filesystem_mount_table(const pl_duck_system_tools_writer_v1 *writer,
                                          pl_duck_system_tools_report_v1 *report) {
    uint32_t count = 0u;
    tool_status status = count_file_rows("/proc/self/mounts", 0, &count);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0109\",\"mount_count\":%" PRIu32 "}\n",
        count);
}

static tool_status storage_block_devices(const pl_duck_system_tools_writer_v1 *writer,
                                         pl_duck_system_tools_report_v1 *report) {
    uint32_t count = 0u;
    tool_status status = count_directory_entries("/sys/block", 0, 0, &count);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0141\",\"block_device_count\":%" PRIu32 "}\n",
        count);
}

static int safe_kernel_name(const char *name) {
    const unsigned char *cursor = (const unsigned char *)name;
    if (cursor == NULL || *cursor == '\0') return 0;
    while (*cursor != '\0') {
        unsigned char c = *cursor++;
        if (!((c >= (unsigned char)'a' && c <= (unsigned char)'z') ||
              (c >= (unsigned char)'A' && c <= (unsigned char)'Z') ||
              (c >= (unsigned char)'0' && c <= (unsigned char)'9') ||
              c == (unsigned char)'_' || c == (unsigned char)'-' ||
              c == (unsigned char)'.' || c == (unsigned char)':'))
            return 0;
    }
    return 1;
}

static int safe_kernel_value(const char *value) {
    const unsigned char *cursor = (const unsigned char *)value;
    if (cursor == NULL || *cursor == '\0') return 0;
    while (*cursor != '\0') {
        unsigned char c = *cursor++;
        if (!((c >= (unsigned char)'a' && c <= (unsigned char)'z') ||
              (c >= (unsigned char)'A' && c <= (unsigned char)'Z') ||
              (c >= (unsigned char)'0' && c <= (unsigned char)'9') ||
              c == (unsigned char)'_' || c == (unsigned char)'-' ||
              c == (unsigned char)'.'))
            return 0;
    }
    return 1;
}

static tool_status network_interface(const pl_duck_system_tools_writer_v1 *writer,
                                     pl_duck_system_tools_report_v1 *report) {
    DIR *directory = opendir("/sys/class/net");
    struct dirent *entry;
    uint32_t count = 0u;
    if (directory == NULL) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    while ((entry = readdir(directory)) != NULL) {
        char state_path[512];
        char mtu_path[512];
        char state[64] = "unknown";
        char mtu[64] = "unknown";
        size_t state_length = 0u;
        size_t mtu_length = 0u;
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        if (!safe_kernel_name(entry->d_name)) continue;
        {
            int state_path_length = snprintf(state_path, sizeof(state_path),
                "/sys/class/net/%s/operstate", entry->d_name);
            int mtu_path_length = snprintf(mtu_path, sizeof(mtu_path),
                "/sys/class/net/%s/mtu", entry->d_name);
            if (state_path_length < 0 || (size_t)state_path_length >= sizeof(state_path) ||
                mtu_path_length < 0 || (size_t)mtu_path_length >= sizeof(mtu_path)) {
                (void)closedir(directory);
                return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
            }
        }
        (void)read_small_file(state_path, state, sizeof(state), &state_length);
        (void)read_small_file(mtu_path, mtu, sizeof(mtu), &mtu_length);
        while (state_length > 0u && (state[state_length - 1u] == '\n' || state[state_length - 1u] == '\r'))
            state[--state_length] = '\0';
        while (mtu_length > 0u && (mtu[mtu_length - 1u] == '\n' || mtu[mtu_length - 1u] == '\r'))
            mtu[--mtu_length] = '\0';
        if (!safe_kernel_value(state)) (void)snprintf(state, sizeof(state), "unknown");
        if (!safe_kernel_value(mtu)) (void)snprintf(mtu, sizeof(mtu), "unknown");
        if (write_format(writer,
            "{\"schema\":\"duck.system-provider-interface.v1\",\"name\":\"%s\",\"state\":\"%s\",\"mtu\":\"%s\"}\n",
            entry->d_name, state, mtu) != PL_DUCK_SYSTEM_TOOLS_OK) {
            (void)closedir(directory);
            return PL_DUCK_SYSTEM_TOOLS_OUTPUT_ERROR;
        }
        if (count == UINT32_MAX) {
            (void)closedir(directory);
            return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
        }
        ++count;
        if (count >= 128u) break;
    }
    if (closedir(directory) != 0) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0199\",\"interface_count\":%" PRIu32 "}\n",
        count);
}

static tool_status network_route(const pl_duck_system_tools_writer_v1 *writer,
                                 pl_duck_system_tools_report_v1 *report) {
    uint32_t count = 0u;
    tool_status status = count_file_rows("/proc/net/route", 1, &count);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    if (report != NULL) report->records_observed = count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0203\",\"ipv4_route_count\":%" PRIu32 "}\n",
        count);
}

static tool_status network_socket_table(const pl_duck_system_tools_writer_v1 *writer,
                                        pl_duck_system_tools_report_v1 *report) {
    static const char *const paths[] = {
        "/proc/net/tcp", "/proc/net/tcp6", "/proc/net/udp", "/proc/net/udp6"
    };
    static const char *const labels[] = {"tcp4", "tcp6", "udp4", "udp6"};
    uint32_t counts[4] = {0u, 0u, 0u, 0u};
    uint32_t index;
    uint64_t total = 0u;
    for (index = 0u; index < 4u; ++index) {
        tool_status status = count_procfs_socket_rows(paths[index], &counts[index]);
        if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
        total += counts[index];
    }
    if (total > UINT32_MAX) return PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED;
    for (index = 0u; index < 4u; ++index) {
        if (write_format(writer,
            "{\"schema\":\"duck.system-provider-socket-count.v1\",\"family\":\"%s\",\"entries\":%" PRIu32 "}\n",
            labels[index], counts[index]) != PL_DUCK_SYSTEM_TOOLS_OK)
            return PL_DUCK_SYSTEM_TOOLS_OUTPUT_ERROR;
    }
    if (report != NULL) {
        report->records_observed = (uint32_t)total;
        report->value_a = counts[0] + (uint64_t)counts[1];
        report->value_b = counts[2] + (uint64_t)counts[3];
    }
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0209\",\"socket_entry_count\":%" PRIu64 "}\n",
        total);
}

static tool_status identity_user_account(const pl_duck_system_tools_writer_v1 *writer,
                                         pl_duck_system_tools_report_v1 *report) {
    int group_count = getgroups(0, NULL);
    if (group_count < 0) return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) report->records_observed = (uint32_t)group_count;
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0265\",\"uid\":%" PRIuMAX ",\"euid\":%" PRIuMAX ",\"gid\":%" PRIuMAX ",\"egid\":%" PRIuMAX ",\"supplementary_group_count\":%d,\"scope\":\"current-process\"}\n",
        (uintmax_t)getuid(), (uintmax_t)geteuid(), (uintmax_t)getgid(),
        (uintmax_t)getegid(), group_count);
}

static tool_status diagnostics_system_snapshot(const pl_duck_system_tools_writer_v1 *writer,
                                               pl_duck_system_tools_report_v1 *report) {
    struct utsname system_name;
    long cpu_count = sysconf(_SC_NPROCESSORS_ONLN);
    long page_size = sysconf(_SC_PAGESIZE);
    struct timespec now;
    tool_status status;
    if (uname(&system_name) != 0 || cpu_count < 1 || page_size < 1 ||
        (uintmax_t)cpu_count > UINT32_MAX ||
        clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) {
        report->records_observed = (uint32_t)cpu_count;
        report->value_a = (uint64_t)page_size;
        report->value_b = (uint64_t)now.tv_sec;
    }
    status = write_bytes(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0361\",\"sysname\":",
        sizeof("{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0361\",\"sysname\":") - 1u);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    status = write_json_string(writer, system_name.sysname);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    status = write_bytes(writer, ",\"release\":", sizeof(",\"release\":") - 1u);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    status = write_json_string(writer, system_name.release);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    status = write_bytes(writer, ",\"machine\":", sizeof(",\"machine\":") - 1u);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    status = write_json_string(writer, system_name.machine);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) return status;
    return write_format(writer,
        ",\"online_cpus\":%ld,\"page_size_bytes\":%ld,\"monotonic_seconds\":%" PRIuMAX "}\n",
        cpu_count, page_size, (uintmax_t)now.tv_sec);
}

static tool_status locale_clock_source(const pl_duck_system_tools_writer_v1 *writer,
                                       pl_duck_system_tools_report_v1 *report) {
    struct timespec resolution;
    if (clock_getres(CLOCK_MONOTONIC, &resolution) != 0)
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) {
        report->value_a = (uint64_t)resolution.tv_sec;
        report->value_b = (uint64_t)resolution.tv_nsec;
    }
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0531\",\"clock\":\"CLOCK_MONOTONIC\",\"resolution_seconds\":%" PRIuMAX ",\"resolution_nanoseconds\":%ld}\n",
        (uintmax_t)resolution.tv_sec, resolution.tv_nsec);
}

static tool_status locale_monotonic_clock(const pl_duck_system_tools_writer_v1 *writer,
                                          pl_duck_system_tools_report_v1 *report) {
    struct timespec now;
    struct timespec resolution;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0 ||
        clock_getres(CLOCK_MONOTONIC, &resolution) != 0)
        return PL_DUCK_SYSTEM_TOOLS_IO_ERROR;
    if (report != NULL) {
        report->value_a = (uint64_t)now.tv_sec;
        report->value_b = (uint64_t)now.tv_nsec;
    }
    return write_format(writer,
        "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"DKSYS-0533\",\"seconds\":%" PRIuMAX ",\"nanoseconds\":%ld,\"resolution_nanoseconds\":%ld}\n",
        (uintmax_t)now.tv_sec, now.tv_nsec, resolution.tv_nsec);
}
#else
#define UNSUPPORTED_HANDLER(name) \
static tool_status name(const pl_duck_system_tools_writer_v1 *writer, \
                        pl_duck_system_tools_report_v1 *report) { \
    (void)writer; (void)report; return PL_DUCK_SYSTEM_TOOLS_UNSUPPORTED_PLATFORM; \
}
UNSUPPORTED_HANDLER(process_registry)
UNSUPPORTED_HANDLER(process_descriptor_table)
UNSUPPORTED_HANDLER(scheduler_run_queue)
UNSUPPORTED_HANDLER(scheduler_cpu_topology)
UNSUPPORTED_HANDLER(memory_virtual_map)
UNSUPPORTED_HANDLER(filesystem_mount_table)
UNSUPPORTED_HANDLER(storage_block_devices)
UNSUPPORTED_HANDLER(network_interface)
UNSUPPORTED_HANDLER(network_route)
UNSUPPORTED_HANDLER(network_socket_table)
UNSUPPORTED_HANDLER(identity_user_account)
UNSUPPORTED_HANDLER(diagnostics_system_snapshot)
UNSUPPORTED_HANDLER(locale_clock_source)
UNSUPPORTED_HANDLER(locale_monotonic_clock)
#endif

size_t pl_duck_system_tools_count_v1(void) {
    return PL_DUCK_SYSTEM_TOOLS_NATIVE_HANDLER_COUNT;
}

const pl_duck_system_tool_descriptor_v1 *
pl_duck_system_tools_at_v1(size_t index) {
    if (index >= PL_DUCK_SYSTEM_TOOLS_NATIVE_HANDLER_COUNT) return NULL;
    return &tools[index].descriptor;
}

const pl_duck_system_tool_descriptor_v1 *
pl_duck_system_tools_find_v1(const char *program_id) {
    size_t index;
    if (program_id == NULL || program_id[0] == '\0') return NULL;
    for (index = 0u; index < PL_DUCK_SYSTEM_TOOLS_NATIVE_HANDLER_COUNT; ++index) {
        if (strcmp(tools[index].descriptor.program_id, program_id) == 0)
            return &tools[index].descriptor;
    }
    return NULL;
}

static int valid_duck_program_id(const char *program_id) {
    size_t index;
    unsigned value = 0u;
    if (program_id == NULL || strlen(program_id) != 10u ||
        memcmp(program_id, "DKSYS-", 6u) != 0)
        return 0;
    for (index = 6u; index < 10u; ++index) {
        unsigned char digit = (unsigned char)program_id[index];
        if (digit < (unsigned char)'0' || digit > (unsigned char)'9')
            return 0;
        value = value * 10u + (unsigned)(digit - (unsigned char)'0');
    }
    return value >= 1u && value <= 563u;
}

pl_duck_system_tools_status_v1 pl_duck_system_tools_dispatch_v1(
    const char *program_id, size_t argument_count, const char *const arguments[],
    const pl_duck_system_tools_writer_v1 *writer,
    pl_duck_system_tools_report_v1 *report) {
    size_t index;
    tool_status status;
    bounded_output bounded;
    pl_duck_system_tools_writer_v1 bounded_writer;
    report_init(report);
    if (program_id == NULL || program_id[0] == '\0' || writer == NULL ||
        writer->write == NULL || (argument_count != 0u && arguments == NULL))
        return finish_report(report, PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
    if (argument_count > PL_DUCK_SYSTEM_TOOLS_MAX_ARGUMENTS)
        return finish_report(report, PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
    for (index = 0u; index < argument_count; ++index) {
        if (arguments[index] == NULL || arguments[index][0] != '\0')
            return finish_report(report, PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
    }
    bounded.destination = writer;
    bounded.bytes_written = 0u;
    bounded_writer.context = &bounded;
    bounded_writer.write = bounded_write;
    for (index = 0u; index < PL_DUCK_SYSTEM_TOOLS_NATIVE_HANDLER_COUNT; ++index) {
        if (strcmp(tools[index].descriptor.program_id, program_id) == 0) {
#if !defined(__linux__)
            (void)write_format(&bounded_writer,
                "{\"schema\":\"duck.system-provider-result.v1\",\"program_id\":\"%s\",\"status\":\"unsupported-platform\"}\n",
                program_id);
            status = PL_DUCK_SYSTEM_TOOLS_UNSUPPORTED_PLATFORM;
#else
            status = tools[index].handler(&bounded_writer, report);
#endif
            return finish_report(report, status);
        }
    }
    return finish_report(report, valid_duck_program_id(program_id)
        ? PL_DUCK_SYSTEM_TOOLS_PROVIDER_UNAVAILABLE
        : PL_DUCK_SYSTEM_TOOLS_NOT_FOUND);
}

const char *pl_duck_system_tools_status_code_v1(
    pl_duck_system_tools_status_v1 status) {
    static const char *const codes[] = {
        "PYT-DUCK-SYS-0000", "PYT-DUCK-SYS-0001", "PYT-DUCK-SYS-0002",
        "PYT-DUCK-SYS-0003", "PYT-DUCK-SYS-0004", "PYT-DUCK-SYS-0005",
        "PYT-DUCK-SYS-0006", "PYT-DUCK-SYS-0007"
    };
    const size_t count = sizeof(codes) / sizeof(codes[0]);
    return (unsigned)status < count ? codes[(unsigned)status]
                                    : "PYT-DUCK-SYS-9999";
}
