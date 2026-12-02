#define _POSIX_C_SOURCE 200809L

#include "vhs_language_host.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <userenv.h>
#include <aclapi.h>
#include <wchar.h>
#else
#include <dirent.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#define VLF_KNOWN_CAPABILITIES (PL_VLF_CAP_PROCESS_SPAWN | PL_VLF_CAP_PROCESS_CANCEL | \
                                PL_VLF_CAP_WORKSPACE_READ | PL_VLF_CAP_WORKSPACE_WRITE)
#define VLF_KNOWN_EFFECTS (PL_VLF_EFFECT_FILE_READ | PL_VLF_EFFECT_FILE_WRITE | \
                           PL_VLF_EFFECT_PROCESS | PL_VLF_EFFECT_NETWORK | \
                           PL_VLF_EFFECT_CLOCK | PL_VLF_EFFECT_DEVICE | PL_VLF_EFFECT_UNSAFE)

static size_t bounded_length(const char *value, size_t capacity) {
    size_t length = 0u;
    if (value == NULL) return capacity;
    while (length < capacity && value[length] != '\0') ++length;
    return length;
}

static int text_present(const char *value, size_t capacity) {
    return value != NULL && capacity != 0u &&
           value[0] != '\0' && bounded_length(value, capacity) < capacity;
}

static void copy_text(char *destination, size_t capacity, const char *source) {
    size_t length;
    if (destination == NULL || capacity == 0u) return;
    destination[0] = '\0';
    if (source == NULL) return;
    length = strlen(source);
    if (length >= capacity) length = capacity - 1u;
    memcpy(destination, source, length);
    destination[length] = '\0';
}

static int identifier_valid(const char *value, size_t capacity) {
    size_t i;
    if (!text_present(value, capacity)) return 0;
    for (i = 0u; value[i] != '\0'; ++i) {
        const unsigned char c = (unsigned char)value[i];
        if (!(isalnum(c) || c == '.' || c == '_' || c == '-')) return 0;
    }
    return 1;
}

static int digest_valid(const char *value) {
    size_t i;
    if (!text_present(value, PL_VLF_DIGEST_CAP) || strlen(value) != 64u) return 0;
    for (i = 0u; i < 64u; ++i) {
        const unsigned char c = (unsigned char)value[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return 0;
    }
    return 1;
}

static int absolute_path_valid(const char *path) {
    size_t i;
    if (!text_present(path, PL_VLF_PATH_CAP)) return 0;
#if defined(_WIN32)
    if (bounded_length(path, PL_VLF_PATH_CAP) < 3u) return 0;
    if (!((isalpha((unsigned char)path[0]) && path[1] == ':' &&
           (path[2] == '\\' || path[2] == '/')) ||
          (path[0] == '\\' && path[1] == '\\'))) return 0;
#else
    if (path[0] != '/') return 0;
#endif
    for (i = 0u; path[i] != '\0'; ++i) {
        if (path[i] == '.' && (i == 0u || path[i - 1u] == '/' || path[i - 1u] == '\\')) {
            if (path[i + 1u] == '.' &&
                (path[i + 2u] == '\0' || path[i + 2u] == '/' || path[i + 2u] == '\\'))
                return 0;
        }
    }
    return 1;
}

static int language_index(const pl_vlf_registry_v1 *registry, const char *id) {
    uint32_t i;
    for (i = 0u; i < registry->language_count; ++i)
        if (strcmp(registry->languages[i].id, id) == 0) return (int)i;
    return -1;
}

static int toolchain_index(const pl_vlf_registry_v1 *registry, const char *id) {
    uint32_t i;
    for (i = 0u; i < registry->toolchain_count; ++i)
        if (strcmp(registry->toolchains[i].id, id) == 0) return (int)i;
    return -1;
}

static int adapter_index(const pl_vlf_registry_v1 *registry, const char *id) {
    uint32_t i;
    for (i = 0u; i < registry->adapter_count; ++i)
        if (strcmp(registry->adapters[i].id, id) == 0) return (int)i;
    return -1;
}

void pl_vlf_registry_init(pl_vlf_registry_v1 *registry) {
    if (registry == NULL) return;
    memset(registry, 0, sizeof(*registry));
    registry->struct_size = (uint32_t)sizeof(*registry);
    registry->abi_version = PL_VLF_ABI_VERSION;
}

static int registry_valid(const pl_vlf_registry_v1 *registry) {
    return registry != NULL &&
           registry->abi_version == PL_VLF_ABI_VERSION &&
           registry->struct_size >= (uint32_t)sizeof(*registry) &&
           registry->language_count <= PL_VLF_MAX_LANGUAGES &&
           registry->toolchain_count <= PL_VLF_MAX_TOOLCHAINS &&
           registry->adapter_count <= PL_VLF_MAX_ADAPTERS;
}

pl_vlf_status pl_vlf_language_register(pl_vlf_registry_v1 *registry,
                                       const pl_vlf_language_v1 *language) {
    uint32_t i;
    if (!registry_valid(registry) || language == NULL) return PL_VLF_INVALID_ARGUMENT;
    if (language->abi_version != PL_VLF_ABI_VERSION ||
        language->struct_size < (uint32_t)sizeof(*language)) return PL_VLF_UNSUPPORTED_ABI;
    if (!identifier_valid(language->id, sizeof(language->id)) ||
        !text_present(language->display_name, sizeof(language->display_name)) ||
        language->extension_count == 0u ||
        language->extension_count > PL_VLF_MAX_EXTENSIONS ||
        language->max_source_bytes == 0u) return PL_VLF_INVALID_ARGUMENT;
    if (language_index(registry, language->id) >= 0) return PL_VLF_DUPLICATE;
    if (registry->language_count >= PL_VLF_MAX_LANGUAGES) return PL_VLF_LIMIT_EXCEEDED;
    for (i = 0u; i < language->extension_count; ++i) {
        const char *extension = language->extensions[i];
        if (!text_present(extension, sizeof(language->extensions[i])) ||
            extension[0] != '.' || extension[1] == '\0') return PL_VLF_INVALID_ARGUMENT;
    }
    registry->languages[registry->language_count++] = *language;
    return PL_VLF_OK;
}

pl_vlf_status pl_vlf_toolchain_register(pl_vlf_registry_v1 *registry,
                                        const pl_vlf_toolchain_v1 *toolchain) {
    if (!registry_valid(registry) || toolchain == NULL) return PL_VLF_INVALID_ARGUMENT;
    if (toolchain->abi_version != PL_VLF_ABI_VERSION ||
        toolchain->struct_size < (uint32_t)sizeof(*toolchain)) return PL_VLF_UNSUPPORTED_ABI;
    if (!identifier_valid(toolchain->id, sizeof(toolchain->id)) ||
        !absolute_path_valid(toolchain->absolute_path) ||
        !text_present(toolchain->version, sizeof(toolchain->version)) ||
        !digest_valid(toolchain->executable_digest)) return PL_VLF_INVALID_ARGUMENT;
    if (toolchain_index(registry, toolchain->id) >= 0) return PL_VLF_DUPLICATE;
    if (registry->toolchain_count >= PL_VLF_MAX_TOOLCHAINS) return PL_VLF_LIMIT_EXCEEDED;
    if (toolchain->available != 1u) return PL_VLF_NOT_FOUND;
    registry->toolchains[registry->toolchain_count++] = *toolchain;
    return PL_VLF_OK;
}

pl_vlf_status pl_vlf_adapter_install(
    pl_vlf_registry_v1 *registry,
    const pl_vlf_adapter_v1 *adapter,
    const unsigned char *canonical_manifest,
    size_t manifest_size,
    const unsigned char *signature,
    size_t signature_size,
    pl_vlf_signature_verifier_fn verify_signature,
    void *verifier_context
) {
    pl_vlf_adapter_v1 accepted;
    if (!registry_valid(registry) || adapter == NULL || canonical_manifest == NULL ||
        manifest_size == 0u || signature == NULL || signature_size == 0u ||
        verify_signature == NULL) return PL_VLF_INVALID_ARGUMENT;
    if (adapter->abi_version != PL_VLF_ABI_VERSION ||
        adapter->struct_size < (uint32_t)sizeof(*adapter)) return PL_VLF_UNSUPPORTED_ABI;
    if (!identifier_valid(adapter->id, sizeof(adapter->id)) ||
        !identifier_valid(adapter->language_id, sizeof(adapter->language_id)) ||
        !identifier_valid(adapter->toolchain_id, sizeof(adapter->toolchain_id)) ||
        !text_present(adapter->version, sizeof(adapter->version)) ||
        !digest_valid(adapter->manifest_digest) ||
        adapter->frontend_kind < PL_VLF_FRONTEND_COMPILER ||
        adapter->frontend_kind > PL_VLF_FRONTEND_DATA_ONLY ||
        (adapter->declared_effects & ~VLF_KNOWN_EFFECTS) != 0u ||
        (adapter->required_capabilities & ~VLF_KNOWN_CAPABILITIES) != 0u ||
        adapter->max_source_bytes == 0u || adapter->max_memory_bytes == 0u ||
        adapter->max_steps == 0u || adapter->max_wall_time_ms == 0u ||
        adapter->network_denied != 1u) return PL_VLF_INVALID_ARGUMENT;
    if (language_index(registry, adapter->language_id) < 0 ||
        toolchain_index(registry, adapter->toolchain_id) < 0) return PL_VLF_NOT_FOUND;
    if (adapter_index(registry, adapter->id) >= 0) return PL_VLF_DUPLICATE;
    if (registry->adapter_count >= PL_VLF_MAX_ADAPTERS) return PL_VLF_LIMIT_EXCEEDED;
    if (adapter->conformance_passed != 1u || adapter->positive_cases == 0u ||
        adapter->negative_cases == 0u || adapter->boundary_cases == 0u) {
        return PL_VLF_CONFORMANCE_REQUIRED;
    }
    if (verify_signature(canonical_manifest, manifest_size, signature, signature_size,
                         adapter->manifest_digest, verifier_context) != 1) {
        return PL_VLF_UNTRUSTED;
    }
    accepted = *adapter;
    accepted.state = PL_VLF_ADAPTER_VERIFIED;
    accepted.signature_verified = 1u;
    registry->adapters[registry->adapter_count++] = accepted;
    return PL_VLF_OK;
}

pl_vlf_status pl_vlf_adapter_resolve(const pl_vlf_registry_v1 *registry,
                                     const char *adapter_id,
                                     pl_vlf_adapter_v1 *out_adapter,
                                     pl_vlf_toolchain_v1 *out_toolchain) {
    int index;
    int tool_index;
    if (!registry_valid(registry) || !identifier_valid(adapter_id, PL_VLF_ID_CAP) ||
        out_adapter == NULL || out_toolchain == NULL) return PL_VLF_INVALID_ARGUMENT;
    index = adapter_index(registry, adapter_id);
    if (index < 0) return PL_VLF_NOT_FOUND;
    if (registry->adapters[index].state != PL_VLF_ADAPTER_VERIFIED ||
        registry->adapters[index].signature_verified != 1u ||
        registry->adapters[index].conformance_passed != 1u) return PL_VLF_UNTRUSTED;
    tool_index = toolchain_index(registry, registry->adapters[index].toolchain_id);
    if (tool_index < 0 || registry->toolchains[tool_index].available != 1u) return PL_VLF_NOT_FOUND;
    *out_adapter = registry->adapters[index];
    *out_toolchain = registry->toolchains[tool_index];
    return PL_VLF_OK;
}

#if defined(_WIN32)
static int executable_file(const char *path) {
    DWORD attributes;
    wchar_t wide[PL_VLF_PATH_CAP];
    int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1,
                                     wide, (int)(sizeof(wide) / sizeof(wide[0])));
    if (length <= 0) return 0;
    attributes = GetFileAttributesW(wide);
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0u;
}
#else
static int executable_file(const char *path) {
    struct stat info;
    return stat(path, &info) == 0 && S_ISREG(info.st_mode) && access(path, X_OK) == 0;
}
#endif

pl_vlf_status pl_vlf_toolchain_discover(const char *const *candidates,
                                        size_t candidate_count,
                                        char *resolved_path,
                                        size_t resolved_path_capacity) {
    size_t candidate_index;
    const char *path_value;
    if (candidates == NULL || candidate_count == 0u || resolved_path == NULL ||
        resolved_path_capacity == 0u) return PL_VLF_INVALID_ARGUMENT;
    resolved_path[0] = '\0';
    for (candidate_index = 0u; candidate_index < candidate_count; ++candidate_index) {
        const char *candidate = candidates[candidate_index];
        if (!text_present(candidate, PL_VLF_PATH_CAP)) continue;
        if (absolute_path_valid(candidate) && executable_file(candidate)) {
            if (strlen(candidate) >= resolved_path_capacity) return PL_VLF_LIMIT_EXCEEDED;
            copy_text(resolved_path, resolved_path_capacity, candidate);
            return PL_VLF_OK;
        }
    }
    path_value = getenv("PATH");
    if (path_value == NULL) return PL_VLF_NOT_FOUND;
    for (candidate_index = 0u; candidate_index < candidate_count; ++candidate_index) {
        const char *candidate = candidates[candidate_index];
        const char *cursor = path_value;
        if (!text_present(candidate, PL_VLF_PATH_CAP) || strchr(candidate, '/') != NULL ||
            strchr(candidate, '\\') != NULL) continue;
        while (*cursor != '\0') {
            const char *end;
            size_t directory_length;
            char full_path[PL_VLF_PATH_CAP];
#if defined(_WIN32)
            end = strchr(cursor, ';');
#else
            end = strchr(cursor, ':');
#endif
            if (end == NULL) end = cursor + strlen(cursor);
            directory_length = (size_t)(end - cursor);
            if (directory_length != 0u &&
                directory_length + 1u + strlen(candidate) + 1u < sizeof(full_path)) {
                memcpy(full_path, cursor, directory_length);
                full_path[directory_length] = '\0';
#if defined(_WIN32)
                (void)strcat(full_path, "\\");
                (void)strcat(full_path, candidate);
                if (!executable_file(full_path)) {
                    size_t n = strlen(full_path);
                    if (n + 4u < sizeof(full_path)) {
                        (void)strcat(full_path, ".exe");
                    }
                }
#else
                (void)strcat(full_path, "/");
                (void)strcat(full_path, candidate);
#endif
                if (executable_file(full_path)) {
                    if (strlen(full_path) >= resolved_path_capacity) return PL_VLF_LIMIT_EXCEEDED;
                    copy_text(resolved_path, resolved_path_capacity, full_path);
                    return PL_VLF_OK;
                }
            }
            cursor = (*end == '\0') ? end : end + 1;
        }
    }
    return PL_VLF_NOT_FOUND;
}

pl_vlf_status pl_vlf_execution_admit(const pl_vlf_registry_v1 *registry,
                                     const pl_vlf_execution_request_v1 *request,
                                     pl_vlf_adapter_v1 *out_adapter,
                                     pl_vlf_toolchain_v1 *out_toolchain) {
    pl_vlf_adapter_v1 adapter;
    pl_vlf_toolchain_v1 toolchain;
    pl_vlf_status status;
    uint32_t i;
    if (!registry_valid(registry) || request == NULL || out_adapter == NULL ||
        out_toolchain == NULL) return PL_VLF_INVALID_ARGUMENT;
    if (request->abi_version != PL_VLF_ABI_VERSION ||
        request->struct_size < (uint32_t)sizeof(*request)) return PL_VLF_UNSUPPORTED_ABI;
    if (request->argument_count > PL_VLF_MAX_ARGUMENTS ||
        request->runtime_path_count > PL_VLF_MAX_RUNTIME_PATHS ||
        (request->argument_count != 0u && request->arguments == NULL) ||
        (request->runtime_path_count != 0u && request->runtime_readonly_paths == NULL) ||
        !absolute_path_valid(request->sandbox_directory) ||
        request->explicit_user_consent != 1u ||
        request->require_network_denied != 1u) return PL_VLF_INVALID_ARGUMENT;
    if ((request->requested_effects & PL_VLF_EFFECT_NETWORK) != 0u ||
        (request->requested_effects & ~VLF_KNOWN_EFFECTS) != 0u) return PL_VLF_CAPABILITY_DENIED;
    for (i = 0u; i < request->argument_count; ++i) {
        if (request->arguments[i] == NULL || strlen(request->arguments[i]) > 4096u)
            return PL_VLF_INVALID_ARGUMENT;
    }
    for (i = 0u; i < request->runtime_path_count; ++i) {
        if (!absolute_path_valid(request->runtime_readonly_paths[i]))
            return PL_VLF_INVALID_ARGUMENT;
    }
    status = pl_vlf_adapter_resolve(registry, request->adapter_id, &adapter, &toolchain);
    if (status != PL_VLF_OK) return status;
    if ((request->requested_effects & ~adapter.declared_effects) != 0u ||
        (adapter.required_capabilities & ~request->granted_capabilities) != 0u ||
        (request->granted_capabilities & PL_VLF_CAP_PROCESS_SPAWN) == 0u) {
        return PL_VLF_CAPABILITY_DENIED;
    }
    if (request->memory_limit_bytes == 0u ||
        request->memory_limit_bytes > adapter.max_memory_bytes ||
        request->step_budget == 0u || request->step_budget > adapter.max_steps ||
        request->wall_time_limit_ms == 0u ||
        request->wall_time_limit_ms > adapter.max_wall_time_ms) return PL_VLF_BUDGET_DENIED;
    *out_adapter = adapter;
    *out_toolchain = toolchain;
    return PL_VLF_OK;
}

#if defined(_WIN32)

static wchar_t *utf8_to_wide(const char *value) {
    int length;
    wchar_t *result;
    if (value == NULL) return NULL;
    length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value, -1, NULL, 0);
    if (length <= 0) return NULL;
    result = (wchar_t *)calloc((size_t)length, sizeof(wchar_t));
    if (result == NULL) return NULL;
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value, -1, result, length) <= 0) {
        free(result);
        return NULL;
    }
    return result;
}

static int append_wide(wchar_t *buffer, size_t capacity, size_t *length,
                       const wchar_t *value) {
    size_t amount = wcslen(value);
    if (*length + amount + 1u > capacity) return 0;
    memcpy(buffer + *length, value, amount * sizeof(wchar_t));
    *length += amount;
    buffer[*length] = L'\0';
    return 1;
}

static int append_environment_entry(wchar_t *buffer, size_t capacity,
                                    size_t *length, const wchar_t *entry) {
    size_t amount;
    if (buffer == NULL || length == NULL || entry == NULL) return 0;
    amount = wcslen(entry) + 1u;
    if (*length > capacity || amount + 1u > capacity - *length) return 0;
    memcpy(buffer + *length, entry, amount * sizeof(wchar_t));
    *length += amount;
    buffer[*length] = L'\0';
    return 1;
}

static int append_quoted_argument(wchar_t *buffer, size_t capacity, size_t *length,
                                  const wchar_t *argument) {
    size_t i = 0u, slashes = 0u;
    int quote = argument[0] == L'\0' || wcspbrk(argument, L" \t\"") != NULL;
    if (!quote) return append_wide(buffer, capacity, length, argument);
    if (!append_wide(buffer, capacity, length, L"\"")) return 0;
    while (argument[i] != L'\0') {
        if (argument[i] == L'\\') {
            ++slashes;
            ++i;
            continue;
        }
        if (argument[i] == L'"') {
            size_t count = slashes * 2u + 1u;
            while (count-- != 0u) if (!append_wide(buffer, capacity, length, L"\\")) return 0;
            if (!append_wide(buffer, capacity, length, L"\"")) return 0;
            slashes = 0u;
            ++i;
            continue;
        }
        while (slashes > 0u) {
            --slashes;
            if (!append_wide(buffer, capacity, length, L"\\")) return 0;
        }
        {
            wchar_t one[2] = { argument[i], L'\0' };
            if (!append_wide(buffer, capacity, length, one)) return 0;
        }
        ++i;
    }
    while (slashes > 0u) {
        --slashes;
        if (!append_wide(buffer, capacity, length, L"\\\\")) return 0;
    }
    return append_wide(buffer, capacity, length, L"\"");
}

typedef struct {
    PACL original_acl;
    PACL granted_acl;
    PSECURITY_DESCRIPTOR descriptor;
    int modified;
} vlf_directory_acl;

static int grant_appcontainer_directory_access(const wchar_t *directory, PSID sid,
                                                vlf_directory_acl *acl_state) {
    EXPLICIT_ACCESSW access_entry;
    DWORD result;
    if (acl_state == NULL) return 0;
    memset(acl_state, 0, sizeof(*acl_state));
    result = GetNamedSecurityInfoW((LPWSTR)directory, SE_FILE_OBJECT,
                                   DACL_SECURITY_INFORMATION, NULL, NULL,
                                   &acl_state->original_acl, NULL,
                                   &acl_state->descriptor);
    if (result != ERROR_SUCCESS) return 0;
    memset(&access_entry, 0, sizeof(access_entry));
    access_entry.grfAccessPermissions = GENERIC_ALL;
    access_entry.grfAccessMode = GRANT_ACCESS;
    access_entry.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
    access_entry.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access_entry.Trustee.TrusteeType = TRUSTEE_IS_USER;
    access_entry.Trustee.ptstrName = (LPWSTR)sid;
    result = SetEntriesInAclW(1u, &access_entry, acl_state->original_acl,
                              &acl_state->granted_acl);
    if (result == ERROR_SUCCESS) {
        result = SetNamedSecurityInfoW((LPWSTR)directory, SE_FILE_OBJECT,
                                       DACL_SECURITY_INFORMATION,
                                       NULL, NULL, acl_state->granted_acl, NULL);
    }
    if (result != ERROR_SUCCESS) {
        if (acl_state->granted_acl != NULL) LocalFree(acl_state->granted_acl);
        if (acl_state->descriptor != NULL) LocalFree(acl_state->descriptor);
        memset(acl_state, 0, sizeof(*acl_state));
        return 0;
    }
    acl_state->modified = 1;
    return 1;
}

static void restore_appcontainer_directory_access(const wchar_t *directory,
                                                   vlf_directory_acl *acl_state) {
    if (acl_state == NULL) return;
    if (acl_state->modified) {
        (void)SetNamedSecurityInfoW((LPWSTR)directory, SE_FILE_OBJECT,
                                    DACL_SECURITY_INFORMATION,
                                    NULL, NULL, acl_state->original_acl, NULL);
    }
    if (acl_state->granted_acl != NULL) LocalFree(acl_state->granted_acl);
    if (acl_state->descriptor != NULL) LocalFree(acl_state->descriptor);
    memset(acl_state, 0, sizeof(*acl_state));
}

static pl_vlf_status execute_appcontainer(const pl_vlf_toolchain_v1 *toolchain,
                                          const pl_vlf_execution_request_v1 *request,
                                          pl_vlf_execution_result_v1 *result) {
    wchar_t *exe = NULL, *workdir = NULL, *command = NULL;
    PSID app_sid = NULL;
    vlf_directory_acl directory_acl;
    int attributes_initialized = 0;
    HANDLE job = NULL, process = NULL, thread = NULL;
    LPPROC_THREAD_ATTRIBUTE_LIST attributes = NULL;
    STARTUPINFOEXW startup;
    PROCESS_INFORMATION process_info;
    SECURITY_CAPABILITIES capabilities;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits;
    wchar_t profile_name[] = L"VHS.LanguageFabric.Runtime";
    wchar_t profile_display[] = L"VHS Language Fabric";
    wchar_t profile_description[] = L"Isolated external language adapter runtime";
    size_t command_capacity = 32768u, command_length = 0u, i;
    SIZE_T attribute_size = 0u;
    HRESULT profile_result;
    DWORD exit_code = 0u, wait_result;
    ULONGLONG start_tick = GetTickCount64();
    pl_vlf_status status = PL_VLF_SANDBOX_UNAVAILABLE;
    wchar_t env_block[8192];
    size_t env_length = 0u;
    wchar_t system_root[MAX_PATH];

    memset(&directory_acl, 0, sizeof(directory_acl));
    exe = utf8_to_wide(toolchain->absolute_path);
    workdir = utf8_to_wide(request->sandbox_directory);
    if (exe == NULL || workdir == NULL) goto cleanup;

    profile_result = CreateAppContainerProfile(profile_name, profile_display,
        profile_description, NULL, 0u, &app_sid);
    if (FAILED(profile_result)) {
        if (HRESULT_CODE(profile_result) != ERROR_ALREADY_EXISTS ||
            FAILED(DeriveAppContainerSidFromAppContainerName(profile_name, &app_sid))) goto cleanup;
    }
    if (!grant_appcontainer_directory_access(workdir, app_sid, &directory_acl)) goto cleanup;

    if (request->argument_count + 1u > PL_VLF_MAX_ARGUMENTS) {
        status = PL_VLF_LIMIT_EXCEEDED;
        goto cleanup;
    }
    command = (wchar_t *)calloc(command_capacity, sizeof(wchar_t));
    if (command == NULL) { status = PL_VLF_IO_ERROR; goto cleanup; }
    if (!append_quoted_argument(command, command_capacity, &command_length, exe)) {
        status = PL_VLF_LIMIT_EXCEEDED; goto cleanup;
    }
    for (i = 0u; i < request->argument_count; ++i) {
        wchar_t *wide_argument = utf8_to_wide(request->arguments[i]);
        if (wide_argument == NULL) { status = PL_VLF_INVALID_ARGUMENT; goto cleanup; }
        if (!append_wide(command, command_capacity, &command_length, L" ") ||
            !append_quoted_argument(command, command_capacity, &command_length, wide_argument)) {
            free(wide_argument); status = PL_VLF_LIMIT_EXCEEDED; goto cleanup;
        }
        free(wide_argument);
    }

    if (GetEnvironmentVariableW(L"SystemRoot", system_root, MAX_PATH) == 0u) {
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }
    {
        wchar_t executable_directory[PL_VLF_PATH_CAP];
        wchar_t path_value[PL_VLF_PATH_CAP + MAX_PATH + 16u];
        wchar_t temp_value[PL_VLF_PATH_CAP + 16u];
        wchar_t tmp_value[PL_VLF_PATH_CAP + 16u];
        wchar_t home_value[PL_VLF_PATH_CAP + 16u];
        wchar_t root_value[MAX_PATH + 16u];
        wchar_t *last_separator;
        if (wcslen(exe) >= (sizeof(executable_directory) / sizeof(executable_directory[0]))) {
            status = PL_VLF_LIMIT_EXCEEDED; goto cleanup;
        }
        (void)wcscpy(executable_directory, exe);
        last_separator = wcsrchr(executable_directory, L'\\');
        {
            wchar_t *alternate_separator = wcsrchr(executable_directory, L'/');
            if (alternate_separator != NULL &&
                (last_separator == NULL || alternate_separator > last_separator)) {
                last_separator = alternate_separator;
            }
        }
        if (last_separator == NULL) {
            status = PL_VLF_INVALID_ARGUMENT; goto cleanup;
        }
        *last_separator = L'\0';
        if (swprintf(path_value, sizeof(path_value) / sizeof(path_value[0]),
                     L"PATH=%ls;%ls\\System32", executable_directory, system_root) < 0 ||
            swprintf(temp_value, sizeof(temp_value) / sizeof(temp_value[0]),
                     L"TEMP=%ls", workdir) < 0 ||
            swprintf(tmp_value, sizeof(tmp_value) / sizeof(tmp_value[0]),
                     L"TMP=%ls", workdir) < 0 ||
            swprintf(home_value, sizeof(home_value) / sizeof(home_value[0]),
                     L"HOME=%ls", workdir) < 0 ||
            swprintf(root_value, sizeof(root_value) / sizeof(root_value[0]),
                     L"SystemRoot=%ls", system_root) < 0) {
            status = PL_VLF_LIMIT_EXCEEDED; goto cleanup;
        }
        env_block[0] = L'\0';
        if (!append_environment_entry(env_block, sizeof(env_block) / sizeof(env_block[0]), &env_length, path_value) ||
            !append_environment_entry(env_block, sizeof(env_block) / sizeof(env_block[0]), &env_length, root_value) ||
            !append_environment_entry(env_block, sizeof(env_block) / sizeof(env_block[0]), &env_length, temp_value) ||
            !append_environment_entry(env_block, sizeof(env_block) / sizeof(env_block[0]), &env_length, tmp_value) ||
            !append_environment_entry(env_block, sizeof(env_block) / sizeof(env_block[0]), &env_length, home_value)) {
            status = PL_VLF_LIMIT_EXCEEDED; goto cleanup;
        }
    }

    memset(&startup, 0, sizeof(startup));
    memset(&process_info, 0, sizeof(process_info));
    memset(&capabilities, 0, sizeof(capabilities));
    memset(&limits, 0, sizeof(limits));
    startup.StartupInfo.cb = sizeof(startup);
    capabilities.AppContainerSid = app_sid;

    (void)InitializeProcThreadAttributeList(NULL, 1u, 0u, &attribute_size);
    attributes = (LPPROC_THREAD_ATTRIBUTE_LIST)HeapAlloc(GetProcessHeap(), 0u, attribute_size);
    if (attributes == NULL || !InitializeProcThreadAttributeList(attributes, 1u, 0u, &attribute_size)) {
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }
    attributes_initialized = 1;
    if (!UpdateProcThreadAttribute(attributes, 0u, PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES,
                                   &capabilities, sizeof(capabilities), NULL, NULL)) {
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }
    startup.lpAttributeList = attributes;

    job = CreateJobObjectW(NULL, NULL);
    if (job == NULL) { status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup; }
    limits.BasicLimitInformation.LimitFlags =
        JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE |
        JOB_OBJECT_LIMIT_PROCESS_MEMORY |
        JOB_OBJECT_LIMIT_ACTIVE_PROCESS;
    limits.BasicLimitInformation.ActiveProcessLimit = 8u;
    limits.ProcessMemoryLimit = (SIZE_T)request->memory_limit_bytes;
    if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation,
                                 &limits, sizeof(limits))) {
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }

    if (!CreateProcessW(exe, command, NULL, NULL, FALSE,
                        CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT |
                        EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW,
                        env_block, workdir, &startup.StartupInfo, &process_info)) {
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }
    process = process_info.hProcess;
    thread = process_info.hThread;
    if (!AssignProcessToJobObject(job, process)) {
        TerminateProcess(process, 1u);
        status = PL_VLF_SANDBOX_UNAVAILABLE; goto cleanup;
    }
    (void)ResumeThread(thread);
    wait_result = WaitForSingleObject(process, (DWORD)request->wall_time_limit_ms);
    if (wait_result == WAIT_TIMEOUT) {
        (void)TerminateJobObject(job, 124u);
        (void)WaitForSingleObject(process, INFINITE);
        status = PL_VLF_PROCESS_TIMEOUT;
        result->exit_code = 124u;
    } else if (wait_result != WAIT_OBJECT_0 || !GetExitCodeProcess(process, &exit_code)) {
        status = PL_VLF_PROCESS_FAILED;
    } else {
        status = PL_VLF_OK;
        result->exit_code = exit_code;
    }
    result->elapsed_time_ms = (uint64_t)(GetTickCount64() - start_tick);

cleanup:
    if (thread != NULL) CloseHandle(thread);
    if (process != NULL) CloseHandle(process);
    if (job != NULL) CloseHandle(job);
    if (attributes != NULL) {
        if (attributes_initialized) DeleteProcThreadAttributeList(attributes);
        HeapFree(GetProcessHeap(), 0u, attributes);
    }
    restore_appcontainer_directory_access(workdir, &directory_acl);
    if (app_sid != NULL) FreeSid(app_sid);
    free(exe);
    free(workdir);
    free(command);
    if (status != PL_VLF_OK && result->diagnostic[0] == '\0')
        copy_text(result->diagnostic, sizeof(result->diagnostic),
                  status == PL_VLF_PROCESS_TIMEOUT ? "sandboxed process exceeded wall-time budget" :
                  "AppContainer process launch failed closed");
    return status;
}

#else

static uint64_t monotonic_ms(void) {
    struct timespec value;
    if (clock_gettime(CLOCK_MONOTONIC, &value) != 0) return 0u;
    return (uint64_t)value.tv_sec * UINT64_C(1000) + (uint64_t)value.tv_nsec / UINT64_C(1000000);
}

static void set_child_limits(const pl_vlf_execution_request_v1 *request) {
    struct rlimit limit;
    uint64_t cpu_seconds = (request->wall_time_limit_ms + 999u) / 1000u + 1u;
    limit.rlim_cur = 0;
    limit.rlim_max = 0;
    (void)setrlimit(RLIMIT_CORE, &limit);

    limit.rlim_cur = (rlim_t)request->memory_limit_bytes;
    limit.rlim_max = (rlim_t)request->memory_limit_bytes;
    (void)setrlimit(RLIMIT_AS, &limit);

    limit.rlim_cur = (rlim_t)cpu_seconds;
    limit.rlim_max = (rlim_t)cpu_seconds;
    (void)setrlimit(RLIMIT_CPU, &limit);

#ifdef RLIMIT_NPROC
    limit.rlim_cur = 16;
    limit.rlim_max = 16;
    (void)setrlimit(RLIMIT_NPROC, &limit);
#endif
    limit.rlim_cur = 32;
    limit.rlim_max = 32;
    (void)setrlimit(RLIMIT_NOFILE, &limit);
}

static pl_vlf_status execute_bubblewrap(const pl_vlf_toolchain_v1 *toolchain,
                                        const pl_vlf_execution_request_v1 *request,
                                        pl_vlf_execution_result_v1 *result) {
    static const char *bwrap_candidates[] = { "bwrap" };
    char bwrap_path[PL_VLF_PATH_CAP];
    char *arguments[96];
    size_t count = 0u, i;
    pid_t child;
    int child_status = 0;
    uint64_t started = monotonic_ms();
    pl_vlf_status status;
    struct stat sandbox_info;

    if (stat(request->sandbox_directory, &sandbox_info) != 0 ||
        !S_ISDIR(sandbox_info.st_mode)) {
        copy_text(result->diagnostic, sizeof(result->diagnostic),
                  "sandbox directory must exist and be a directory");
        return PL_VLF_INVALID_ARGUMENT;
    }
    status = pl_vlf_toolchain_discover(bwrap_candidates, 1u, bwrap_path, sizeof(bwrap_path));
    if (status != PL_VLF_OK) {
        copy_text(result->diagnostic, sizeof(result->diagnostic),
                  "bubblewrap is required; execution remains disabled without a namespace sandbox");
        return PL_VLF_SANDBOX_UNAVAILABLE;
    }
#define PUSH_ARG(value) do { if (count + 1u >= sizeof(arguments) / sizeof(arguments[0])) return PL_VLF_LIMIT_EXCEEDED; arguments[count++] = (char *)(value); } while (0)
    PUSH_ARG(bwrap_path);
    PUSH_ARG("--die-with-parent");
    PUSH_ARG("--new-session");
    PUSH_ARG("--unshare-all");
    PUSH_ARG("--ro-bind-try"); PUSH_ARG("/usr"); PUSH_ARG("/usr");
    PUSH_ARG("--ro-bind-try"); PUSH_ARG("/bin"); PUSH_ARG("/bin");
    PUSH_ARG("--ro-bind-try"); PUSH_ARG("/lib"); PUSH_ARG("/lib");
    PUSH_ARG("--ro-bind-try"); PUSH_ARG("/lib64"); PUSH_ARG("/lib64");
    PUSH_ARG("--ro-bind-try"); PUSH_ARG("/etc/ld.so.cache"); PUSH_ARG("/etc/ld.so.cache");
    PUSH_ARG("--proc"); PUSH_ARG("/proc");
    PUSH_ARG("--dev"); PUSH_ARG("/dev");
    PUSH_ARG("--tmpfs"); PUSH_ARG("/tmp");
    for (i = 0u; i < request->runtime_path_count; ++i) {
        PUSH_ARG("--ro-bind");
        PUSH_ARG(request->runtime_readonly_paths[i]);
        PUSH_ARG(request->runtime_readonly_paths[i]);
    }
    PUSH_ARG("--bind"); PUSH_ARG(request->sandbox_directory); PUSH_ARG("/workspace");
    PUSH_ARG("--chdir"); PUSH_ARG("/workspace");
    PUSH_ARG("--setenv"); PUSH_ARG("HOME"); PUSH_ARG("/workspace");
    PUSH_ARG("--setenv"); PUSH_ARG("TMPDIR"); PUSH_ARG("/tmp");
    PUSH_ARG("--setenv"); PUSH_ARG("PATH"); PUSH_ARG("/usr/bin:/bin");
    PUSH_ARG("--");
    PUSH_ARG(toolchain->absolute_path);
    for (i = 0u; i < request->argument_count; ++i) PUSH_ARG(request->arguments[i]);
    arguments[count] = NULL;
#undef PUSH_ARG

    child = fork();
    if (child < 0) {
        copy_text(result->diagnostic, sizeof(result->diagnostic), "fork failed");
        return PL_VLF_PROCESS_FAILED;
    }
    if (child == 0) {
        (void)setpgid(0, 0);
        set_child_limits(request);
        (void)execv(bwrap_path, arguments);
        _exit(127);
    }
    (void)setpgid(child, child);
    for (;;) {
        pid_t waited = waitpid(child, &child_status, WNOHANG);
        if (waited == child) break;
        if (waited < 0 && errno != EINTR) {
            (void)kill(-child, SIGKILL);
            (void)waitpid(child, &child_status, 0);
            return PL_VLF_PROCESS_FAILED;
        }
        if (monotonic_ms() - started >= request->wall_time_limit_ms) {
            (void)kill(-child, SIGKILL);
            (void)waitpid(child, &child_status, 0);
            result->elapsed_time_ms = monotonic_ms() - started;
            result->exit_code = 124u;
            copy_text(result->diagnostic, sizeof(result->diagnostic),
                      "sandboxed process exceeded wall-time budget");
            return PL_VLF_PROCESS_TIMEOUT;
        }
        {
            struct timespec pause_time = { 0, 10000000L };
            (void)nanosleep(&pause_time, NULL);
        }
    }
    result->elapsed_time_ms = monotonic_ms() - started;
    if (WIFEXITED(child_status)) {
        result->exit_code = (uint32_t)WEXITSTATUS(child_status);
        return PL_VLF_OK;
    }
    if (WIFSIGNALED(child_status)) {
        result->exit_code = 128u + (uint32_t)WTERMSIG(child_status);
        copy_text(result->diagnostic, sizeof(result->diagnostic), "sandboxed process terminated by signal");
    }
    return PL_VLF_PROCESS_FAILED;
}

#endif

pl_vlf_status pl_vlf_execute(const pl_vlf_registry_v1 *registry,
                             const pl_vlf_execution_request_v1 *request,
                             pl_vlf_execution_result_v1 *result) {
    pl_vlf_adapter_v1 adapter;
    pl_vlf_toolchain_v1 toolchain;
    pl_vlf_status status;
    if (result == NULL) return PL_VLF_INVALID_ARGUMENT;
    memset(result, 0, sizeof(*result));
    result->struct_size = (uint32_t)sizeof(*result);
    result->abi_version = PL_VLF_ABI_VERSION;
    status = pl_vlf_execution_admit(registry, request, &adapter, &toolchain);
    if (status != PL_VLF_OK) {
        result->status = (uint32_t)status;
        copy_text(result->diagnostic, sizeof(result->diagnostic), pl_vlf_status_name(status));
        return status;
    }
#if defined(_WIN32)
    status = execute_appcontainer(&toolchain, request, result);
#else
    status = execute_bubblewrap(&toolchain, request, result);
#endif
    result->status = (uint32_t)status;
    return status;
}

const char *pl_vlf_status_name(pl_vlf_status status) {
    switch (status) {
        case PL_VLF_OK: return "ok";
        case PL_VLF_INVALID_ARGUMENT: return "invalid_argument";
        case PL_VLF_UNSUPPORTED_ABI: return "unsupported_abi";
        case PL_VLF_LIMIT_EXCEEDED: return "limit_exceeded";
        case PL_VLF_DUPLICATE: return "duplicate";
        case PL_VLF_NOT_FOUND: return "not_found";
        case PL_VLF_UNTRUSTED: return "untrusted";
        case PL_VLF_CONFORMANCE_REQUIRED: return "conformance_required";
        case PL_VLF_CAPABILITY_DENIED: return "capability_denied";
        case PL_VLF_BUDGET_DENIED: return "budget_denied";
        case PL_VLF_SANDBOX_UNAVAILABLE: return "sandbox_unavailable";
        case PL_VLF_PROCESS_FAILED: return "process_failed";
        case PL_VLF_PROCESS_TIMEOUT: return "process_timeout";
        case PL_VLF_IO_ERROR: return "io_error";
        default: return "unknown_status";
    }
}
