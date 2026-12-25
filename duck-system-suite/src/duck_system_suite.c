#ifndef _WIN32
#define _XOPEN_SOURCE 700
#endif
#include "duck_system_suite.h"
#include "processor_evidence.h"
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#ifndef S_ISDIR
#define S_ISDIR(mode) (((mode) & _S_IFMT) == _S_IFDIR)
#endif
#ifndef S_ISREG
#define S_ISREG(mode) (((mode) & _S_IFMT) == _S_IFREG)
#endif
#else
#include <dirent.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <unistd.h>
#endif

#define HASH_LIMIT (64u * 1024u * 1024u)
#define ENTRY_LIMIT 200u
#define PROCESS_LIMIT 128u
#define LOG_LINES 40u
#define LOG_READ_LIMIT (8u * 1024u * 1024u)

static const char *arg_path(int argc, char **argv)
{
    return argc > 0 && argv != NULL && argv[0] != NULL ? argv[0] : ".";
}

static int need_arg(const char *name, const char *what)
{
    fprintf(stderr, "%s: expected %s\n", name, what);
    return 64;
}

static int host_snapshot(void)
{
#ifdef _WIN32
    SYSTEM_INFO info;
    char name[MAX_COMPUTERNAME_LENGTH + 1u];
    DWORD size = (DWORD)sizeof name;
    if (!GetComputerNameA(name, &size)) strcpy(name, "unknown");
    GetNativeSystemInfo(&info);
    puts("schema: duck.host-snapshot.v1");
    printf("host: %s\nplatform: Windows\nlogical_processors: %lu\npage_size: %lu\n",
           name, (unsigned long)info.dwNumberOfProcessors, (unsigned long)info.dwPageSize);
#else
    struct utsname info;
    long cpus = sysconf(_SC_NPROCESSORS_ONLN);
    if (uname(&info) != 0) { perror("uname"); return 2; }
    puts("schema: duck.host-snapshot.v1");
    printf("host: %s\nplatform: %s\nrelease: %s\nmachine: %s\nlogical_processors: %ld\n",
           info.nodename, info.sysname, info.release, info.machine, cpus > 0 ? cpus : 0L);
#endif
    return 0;
}

static int version_info(void)
{
    puts("Duck System Suite 1.0.0");
    puts("backend: Pytyliki C11");
    puts("catalog: pytyliki.duck-system-suite.v1 (563 programs)");
    return 0;
}

static int cpu_info(void)
{
#ifdef _WIN32
    SYSTEM_INFO info;
    GetNativeSystemInfo(&info);
    printf("logical_processors: %lu\npage_size: %lu\narchitecture_code: %u\n",
           (unsigned long)info.dwNumberOfProcessors, (unsigned long)info.dwPageSize,
           (unsigned)info.wProcessorArchitecture);
#else
    FILE *file = fopen("/proc/cpuinfo", "r");
    char line[512];
    long cpus = sysconf(_SC_NPROCESSORS_ONLN);
    int found = 0;
    if (file != NULL) {
        while (fgets(line, sizeof line, file) != NULL) {
            if (strncmp(line, "model name", 10u) == 0 ||
                strncmp(line, "Hardware", 8u) == 0 ||
                strncmp(line, "vendor_id", 9u) == 0) {
                fputs(line, stdout);
                if (++found == 3) break;
            }
        }
        fclose(file);
    }
    printf("logical_processors: %ld\n", cpus > 0 ? cpus : 0L);
    if (!found) puts("cpu_model: unavailable");
#endif
    return 0;
}

static int memory_info(void)
{
#ifdef _WIN32
    MEMORYSTATUSEX state;
    state.dwLength = sizeof state;
    if (!GlobalMemoryStatusEx(&state)) { fprintf(stderr, "memory query failed: %lu\n", (unsigned long)GetLastError()); return 2; }
    printf("physical_total_bytes: %" PRIu64 "\nphysical_available_bytes: %" PRIu64 "\n",
           (uint64_t)state.ullTotalPhys, (uint64_t)state.ullAvailPhys);
#else
    FILE *file = fopen("/proc/meminfo", "r");
    char line[256];
    unsigned long long total = 0u, free_bytes = 0u, swap_total = 0u, swap_free = 0u;
    if (file == NULL) { perror("/proc/meminfo"); return 2; }
    while (fgets(line, sizeof line, file) != NULL) {
        unsigned long long value = 0u;
        if (sscanf(line, "MemTotal: %llu", &value) == 1) total = value;
        else if (sscanf(line, "MemAvailable: %llu", &value) == 1) free_bytes = value;
        else if (sscanf(line, "SwapTotal: %llu", &value) == 1) swap_total = value;
        else if (sscanf(line, "SwapFree: %llu", &value) == 1) swap_free = value;
    }
    fclose(file);
    printf("physical_total_bytes: %" PRIu64 "\nphysical_available_bytes: %" PRIu64 "\nswap_total_bytes: %" PRIu64 "\nswap_free_bytes: %" PRIu64 "\n",
           (uint64_t)total * 1024u, (uint64_t)free_bytes * 1024u,
           (uint64_t)swap_total * 1024u, (uint64_t)swap_free * 1024u);
#endif
    return 0;
}

static int process_list(void)
{
#ifdef _WIN32
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0u);
    PROCESSENTRY32 entry;
    size_t count = 0u;
    if (snap == INVALID_HANDLE_VALUE) { fprintf(stderr, "process snapshot failed: %lu\n", (unsigned long)GetLastError()); return 2; }
    memset(&entry, 0, sizeof entry); entry.dwSize = sizeof entry;
    puts("PID     COMMAND");
    if (Process32First(snap, &entry)) do {
        printf("%-7lu %s\n", (unsigned long)entry.th32ProcessID, entry.szExeFile);
        ++count;
    } while (count < PROCESS_LIMIT && Process32Next(snap, &entry));
    CloseHandle(snap);
    printf("shown: %u (bounded)\n", (unsigned)count);
#else
    DIR *dir = opendir("/proc");
    struct dirent *entry;
    size_t count = 0u;
    if (dir == NULL) { perror("/proc"); return 2; }
    puts("PID     COMMAND");
    while ((entry = readdir(dir)) != NULL && count < PROCESS_LIMIT) {
        char *end = NULL;
        long pid = strtol(entry->d_name, &end, 10);
        char path[PATH_MAX], command[256];
        FILE *file;
        if (end == entry->d_name || *end != '\0' || pid <= 0) continue;
        if (snprintf(path, sizeof path, "/proc/%ld/comm", pid) >= (int)sizeof path) continue;
        file = fopen(path, "r");
        if (file == NULL) continue;
        if (fgets(command, sizeof command, file) == NULL) { fclose(file); continue; }
        fclose(file);
        command[strcspn(command, "\r\n")] = '\0';
        printf("%-7ld %s\n", pid, command);
        ++count;
    }
    closedir(dir);
    printf("shown: %u (bounded)\n", (unsigned)count);
#endif
    return 0;
}

static int file_inspect(const char *path)
{
    struct stat info;
    if (stat(path, &info) != 0) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    printf("path: %s\nsize_bytes: %" PRIu64 "\nmodified_epoch: %" PRId64 "\nmode: %o\n",
           path, (uint64_t)info.st_size, (int64_t)info.st_mtime, (unsigned)(info.st_mode & 07777u));
    printf("type: %s\n", S_ISDIR(info.st_mode) ? "directory" : S_ISREG(info.st_mode) ? "regular-file" : "other");
    return 0;
}

static int directory_list(const char *path)
{
#ifdef _WIN32
    WIN32_FIND_DATAA data;
    char pattern[MAX_PATH];
    HANDLE search;
    size_t count = 0u;
    if (snprintf(pattern, sizeof pattern, "%s\\*", path) >= (int)sizeof pattern) return need_arg("directory-list", "shorter path");
    search = FindFirstFileA(pattern, &data);
    if (search == INVALID_HANDLE_VALUE) { fprintf(stderr, "directory query failed: %lu\n", (unsigned long)GetLastError()); return 2; }
    do {
        printf("%s%s\n", data.cFileName, (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? "/" : "");
        ++count;
    } while (count < ENTRY_LIMIT && FindNextFileA(search, &data));
    FindClose(search);
    printf("shown: %u (bounded)\n", (unsigned)count);
#else
    DIR *dir = opendir(path);
    struct dirent *entry;
    size_t count = 0u;
    if (dir == NULL) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    while ((entry = readdir(dir)) != NULL && count < ENTRY_LIMIT) { puts(entry->d_name); ++count; }
    closedir(dir);
    printf("shown: %u (bounded)\n", (unsigned)count);
#endif
    return 0;
}

static int file_hash(const char *path)
{
    FILE *file = fopen(path, "rb");
    unsigned char *buffer;
    long length;
    size_t bytes;
    char digest[PL_TR_SHA256_HEX_SIZE];
    if (file == NULL) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    if (fseek(file, 0L, SEEK_END) != 0 || (length = ftell(file)) < 0L ||
        (unsigned long)length > (unsigned long)HASH_LIMIT || fseek(file, 0L, SEEK_SET) != 0) {
        fclose(file); fputs("file exceeds 64 MiB or is not seekable\n", stderr); return 2;
    }
    buffer = (unsigned char *)malloc(length == 0L ? 1u : (size_t)length);
    if (buffer == NULL) { fclose(file); fputs("out of memory\n", stderr); return 2; }
    bytes = fread(buffer, 1u, (size_t)length, file);
    if (bytes != (size_t)length || ferror(file)) { free(buffer); fclose(file); fputs("short file read\n", stderr); return 2; }
    fclose(file);
    if (pl_tr_sha256_hex(buffer, bytes, digest) != 0) { free(buffer); fputs("SHA-256 failed\n", stderr); return 2; }
    printf("%s  %s\n", digest, path);
    free(buffer);
    return 0;
}

static int network_interfaces(void)
{
#ifdef _WIN32
    puts("network interface provider is not enabled on this platform");
    return 3;
#else
    DIR *dir = opendir("/sys/class/net");
    struct dirent *entry;
    size_t count = 0u;
    if (dir == NULL) { perror("/sys/class/net"); return 2; }
    while ((entry = readdir(dir)) != NULL && count < ENTRY_LIMIT) {
        if (entry->d_name[0] != '.') {
            puts(entry->d_name);
            ++count;
        }
    }
    closedir(dir);
    printf("shown: %u (bounded)\n", (unsigned)count);
    return 0;
#endif
}

static int kernel_info(void)
{
#ifdef _WIN32
    puts("platform: Windows (kernel version provider not enabled)");
    return 3;
#else
    struct utsname info;
    if (uname(&info) != 0) { perror("uname"); return 2; }
    printf("kernel: %s\nrelease: %s\nmachine: %s\n", info.sysname, info.release, info.machine);
    return 0;
#endif
}

static int disk_usage(const char *path)
{
#ifdef _WIN32
    ULARGE_INTEGER available, total, free_bytes;
    if (!GetDiskFreeSpaceExA(path, &available, &total, &free_bytes)) { fprintf(stderr, "disk query failed: %lu\n", (unsigned long)GetLastError()); return 2; }
    printf("total_bytes: %" PRIu64 "\nfree_bytes: %" PRIu64 "\navailable_bytes: %" PRIu64 "\n",
           (uint64_t)total.QuadPart, (uint64_t)free_bytes.QuadPart, (uint64_t)available.QuadPart);
#else
    struct statvfs info;
    if (statvfs(path, &info) != 0) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    printf("total_bytes: %" PRIu64 "\nfree_bytes: %" PRIu64 "\navailable_bytes: %" PRIu64 "\n",
           (uint64_t)info.f_blocks * (uint64_t)info.f_frsize,
           (uint64_t)info.f_bfree * (uint64_t)info.f_frsize,
           (uint64_t)info.f_bavail * (uint64_t)info.f_frsize);
#endif
    return 0;
}

static int permission_audit(const char *path)
{
    struct stat info;
    if (stat(path, &info) != 0) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    printf("path: %s\nmode: %04o\n", path, (unsigned)(info.st_mode & 07777u));
#ifdef _WIN32
    puts("ACL details are not available from this POSIX-mode view");
#else
    printf("owner_write: %s\ngroup_write: %s\nother_write: %s\n",
           (info.st_mode & S_IWUSR) ? "yes" : "no",
           (info.st_mode & S_IWGRP) ? "yes" : "no",
           (info.st_mode & S_IWOTH) ? "yes" : "no");
    if ((info.st_mode & (S_IWGRP | S_IWOTH)) != 0) puts("finding: group-or-other-writable; review ownership");
#endif
    return 0;
}

static int log_tail(const char *path)
{
    FILE *file = fopen(path, "r");
    char lines[LOG_LINES][1024];
    size_t count = 0u, next = 0u, i, bytes = 0u;
    if (file == NULL) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    while (fgets(lines[next], sizeof lines[next], file) != NULL) {
        size_t length;
        lines[next][sizeof lines[next] - 1u] = '\0';
        length = strlen(lines[next]);
        if (length > LOG_READ_LIMIT - bytes) {
            fclose(file);
            fputs("log exceeds the 8 MiB read limit\n", stderr);
            return 2;
        }
        bytes += length;
        next = (next + 1u) % LOG_LINES;
        if (count < LOG_LINES) ++count;
    }
    if (ferror(file)) { fclose(file); fputs("log read failed\n", stderr); return 2; }
    fclose(file);
    for (i = 0u; i < count; ++i) fputs(lines[(next + LOG_LINES - count + i) % LOG_LINES], stdout);
    return 0;
}

static int elf_inspect(const char *path)
{
    unsigned char header[20];
    FILE *file = fopen(path, "rb");
    size_t count;
    unsigned machine;
    if (file == NULL) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    count = fread(header, 1u, sizeof header, file);
    fclose(file);
    if (count < sizeof header || memcmp(header, "\177ELF", 4u) != 0) { fputs("not a complete ELF header\n", stderr); return 2; }
    machine = header[5] == 2u ? ((unsigned)header[18] << 8u) | header[19] : ((unsigned)header[19] << 8u) | header[18];
    printf("format: ELF\nclass: %s\nendianness: %s\nmachine: %u\n",
           header[4] == 2u ? "64-bit" : header[4] == 1u ? "32-bit" : "unknown",
           header[5] == 1u ? "little" : header[5] == 2u ? "big" : "unknown", machine);
    return 0;
}

static int path_resolve(const char *path)
{
#ifdef _WIN32
    char resolved[MAX_PATH];
    DWORD length = GetFullPathNameA(path, (DWORD)sizeof resolved, resolved, NULL);
    if (length == 0u || length >= sizeof resolved) { fprintf(stderr, "resolve failed: %lu\n", (unsigned long)GetLastError()); return 2; }
    puts(resolved);
#else
    char resolved[PATH_MAX];
    if (realpath(path, resolved) == NULL) { fprintf(stderr, "%s: %s\n", path, strerror(errno)); return 2; }
    puts(resolved);
#endif
    return 0;
}

static int display_info(void)
{
#ifdef _WIN32
    printf("width: %d\nheight: %d\n", GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
#else
    const char *wayland = getenv("WAYLAND_DISPLAY");
    const char *x11 = getenv("DISPLAY");
    printf("wayland_display: %s\nx11_display: %s\n",
           wayland != NULL ? wayland : "unavailable", x11 != NULL ? x11 : "unavailable");
#endif
    return 0;
}

static int cpu_bench(int argc, char **argv)
{
    unsigned long long iterations = 1000000ull, i;
    volatile uint64_t checksum = UINT64_C(0x9e3779b97f4a7c15);
    clock_t start, end;
    if (argc > 0) {
        char *tail = NULL;
        unsigned long long value = strtoull(argv[0], &tail, 10);
        if (tail == argv[0] || *tail != '\0' || value == 0ull || value > 50000000ull) {
            fputs("iterations must be in range 1..50000000\n", stderr); return 64;
        }
        iterations = value;
    }
    start = clock();
    for (i = 0ull; i < iterations; ++i) checksum ^= (uint64_t)i + (checksum << 7u) + (checksum >> 3u);
    end = clock();
    if (start == (clock_t)-1 || end == (clock_t)-1) { fputs("clock() unavailable\n", stderr); return 3; }
    printf("iterations: %llu\nelapsed_seconds: %.6f\nchecksum: %" PRIu64 "\n",
           iterations, (double)(end - start) / CLOCKS_PER_SEC, (uint64_t)checksum);
    puts("scope: bounded synthetic integer workload; not a cross-machine performance score");
    return 0;
}

int duck_system_program_run(const duck_system_program *program, int argc, char **argv)
{
    const char *path;
    if (program == NULL) { fputs("unknown program\n", stderr); return 64; }
    if (strcmp(program->maturity, "delegated") == 0) {
        printf("delegated to Duck-owned command: dak-tools %s\n", program->dak_command ? program->dak_command : program->name);
        puts("DAK's permission broker must authorize execution separately.");
        return 5;
    }
    if (strcmp(program->maturity, "implemented") != 0 || program->handler == NULL) {
        fprintf(stderr, "%s is catalogued but not shipped yet\n", program->id); return 4;
    }
    path = arg_path(argc, argv);
    if (strcmp(program->handler, "host_snapshot") == 0) return host_snapshot();
    if (strcmp(program->handler, "version") == 0) return version_info();
    if (strcmp(program->handler, "cpu_info") == 0) return cpu_info();
    if (strcmp(program->handler, "memory_info") == 0) return memory_info();
    if (strcmp(program->handler, "process_list") == 0) return process_list();
    if (strcmp(program->handler, "file_inspect") == 0) return file_inspect(path);
    if (strcmp(program->handler, "directory_list") == 0) return directory_list(path);
    if (strcmp(program->handler, "file_hash") == 0) return argc < 1 ? need_arg(program->name, "a file path") : file_hash(path);
    if (strcmp(program->handler, "network_interfaces") == 0) return network_interfaces();
    if (strcmp(program->handler, "kernel_info") == 0) return kernel_info();
    if (strcmp(program->handler, "disk_usage") == 0) return disk_usage(path);
    if (strcmp(program->handler, "permission_audit") == 0) return argc < 1 ? need_arg(program->name, "a path") : permission_audit(path);
    if (strcmp(program->handler, "log_tail") == 0) return argc < 1 ? need_arg(program->name, "a log file") : log_tail(path);
    if (strcmp(program->handler, "elf_inspect") == 0) return argc < 1 ? need_arg(program->name, "an ELF file") : elf_inspect(path);
    if (strcmp(program->handler, "path_resolve") == 0) return argc < 1 ? need_arg(program->name, "a path") : path_resolve(path);
    if (strcmp(program->handler, "display_info") == 0) return display_info();
    if (strcmp(program->handler, "cpu_bench") == 0) return cpu_bench(argc, argv);
    fputs("program registry entry has no native handler\n", stderr);
    return 4;
}
