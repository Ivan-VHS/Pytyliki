#define _POSIX_C_SOURCE 200809L
#include "pytyliki_native_compiler.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#if defined(__linux__) && defined(__x86_64__)
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

static uint8_t arena_memory[1024u * 1024u];
static uint8_t object_memory[32u * 1024u];
static pytyliki_source_module_v1 module;
static pytyliki_native_arena_v1 arena;
static pytyliki_native_buffer_v1 output;
static pytyliki_native_report_v1 report;

static void reset_module(void) {
    memset(&module, 0, sizeof(module));
    module.struct_size = (uint32_t)sizeof(module);
    module.abi_version = PYTYLIKI_SOURCE_ABI_V1;
    module.function_count = 1u;
    (void)snprintf(module.module_name, sizeof(module.module_name), "native.test");
    (void)snprintf(module.target, sizeof(module.target), "x86_64");
}

static void build_identity(void) {
    pytyliki_source_function_v1 *fn;
    pytyliki_source_operation_v1 *op;
    reset_module();
    fn = &module.functions[0];
    (void)snprintf(fn->name, sizeof(fn->name), "identity_u64");
    fn->return_type = PYTYLIKI_TYPE_U64;
    fn->parameter_count = 1u;
    fn->operation_count = 1u;
    (void)snprintf(fn->parameters[0].name,
                   sizeof(fn->parameters[0].name), "value");
    fn->parameters[0].type = PYTYLIKI_TYPE_U64;
    op = &fn->operations[0];
    op->statement_kind = PYTYLIKI_STATEMENT_RETURN_VALUE;
    op->argument_count = 1u;
    op->arguments[0].kind = PYTYLIKI_VALUE_VARIABLE;
    op->arguments[0].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(op->arguments[0].text,
                   sizeof(op->arguments[0].text), "value");
}

static void build_rotate(void) {
    pytyliki_source_function_v1 *fn;
    pytyliki_source_operation_v1 *bind;
    pytyliki_source_operation_v1 *ret;
    reset_module();
    fn = &module.functions[0];
    (void)snprintf(fn->name, sizeof(fn->name), "rotate_left");
    fn->return_type = PYTYLIKI_TYPE_U64;
    fn->parameter_count = 2u;
    fn->local_count = 1u;
    fn->operation_count = 2u;
    (void)snprintf(fn->parameters[0].name,
                   sizeof(fn->parameters[0].name), "word");
    fn->parameters[0].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(fn->parameters[1].name,
                   sizeof(fn->parameters[1].name), "count");
    fn->parameters[1].type = PYTYLIKI_TYPE_U32;
    (void)snprintf(fn->locals[0].name, sizeof(fn->locals[0].name), "rotated");
    fn->locals[0].type = PYTYLIKI_TYPE_U64;
    bind = &fn->operations[0];
    bind->statement_kind = PYTYLIKI_STATEMENT_BIND;
    bind->intrinsic_id = PYTYLIKI_INTRINSIC_BITS_ROTATE_LEFT_U64;
    bind->result_type = PYTYLIKI_TYPE_U64;
    bind->argument_count = 2u;
    (void)snprintf(bind->binding_name, sizeof(bind->binding_name), "rotated");
    bind->arguments[0].kind = PYTYLIKI_VALUE_VARIABLE;
    bind->arguments[0].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(bind->arguments[0].text, sizeof(bind->arguments[0].text), "word");
    bind->arguments[1].kind = PYTYLIKI_VALUE_VARIABLE;
    bind->arguments[1].type = PYTYLIKI_TYPE_U32;
    (void)snprintf(bind->arguments[1].text, sizeof(bind->arguments[1].text), "count");
    ret = &fn->operations[1];
    ret->statement_kind = PYTYLIKI_STATEMENT_RETURN_VALUE;
    ret->argument_count = 1u;
    ret->arguments[0].kind = PYTYLIKI_VALUE_VARIABLE;
    ret->arguments[0].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(ret->arguments[0].text, sizeof(ret->arguments[0].text), "rotated");
}

static void build_add(uint32_t intrinsic_id, const char *name) {
    pytyliki_source_function_v1 *fn;
    pytyliki_source_operation_v1 *op;
    reset_module();
    fn = &module.functions[0];
    (void)snprintf(fn->name, sizeof(fn->name), "%s", name);
    fn->return_type = PYTYLIKI_TYPE_U64;
    fn->parameter_count = 2u;
    fn->operation_count = 1u;
    (void)snprintf(fn->parameters[0].name, sizeof(fn->parameters[0].name), "left");
    (void)snprintf(fn->parameters[1].name, sizeof(fn->parameters[1].name), "right");
    fn->parameters[0].type = PYTYLIKI_TYPE_U64;
    fn->parameters[1].type = PYTYLIKI_TYPE_U64;
    op = &fn->operations[0];
    op->statement_kind = PYTYLIKI_STATEMENT_RETURN_CALL;
    op->intrinsic_id = intrinsic_id;
    op->argument_count = 2u;
    op->result_type = PYTYLIKI_TYPE_U64;
    op->arguments[0].kind = PYTYLIKI_VALUE_VARIABLE;
    op->arguments[0].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(op->arguments[0].text, sizeof(op->arguments[0].text), "left");
    op->arguments[1].kind = PYTYLIKI_VALUE_VARIABLE;
    op->arguments[1].type = PYTYLIKI_TYPE_U64;
    (void)snprintf(op->arguments[1].text, sizeof(op->arguments[1].text), "right");
}

static pytyliki_native_status_v1 compile(uint32_t abi, uint32_t object_kind,
                                         uint32_t ibt) {
    pytyliki_native_options_v1 options;
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    arena.used = 0u;
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);
    output.size = 0u;
    options.abi_kind = abi;
    options.object_kind = object_kind;
    options.enable_ibt = ibt;
    return pytyliki_native_compile_module_v1(
        &module, &options, &arena, &output, &report);
}

static int contains_bytes(const uint8_t *haystack, uint32_t haystack_size,
                          const uint8_t *needle, uint32_t needle_size) {
    uint32_t i;
    if (needle_size > haystack_size) return 0;
    for (i = 0u; i <= haystack_size - needle_size; ++i)
        if (memcmp(haystack + i, needle, needle_size) == 0) return 1;
    return 0;
}

static void test_arena_bounds(void) {
    uint8_t bytes[16];
    pytyliki_native_arena_v1 local = {bytes, (uint32_t)sizeof(bytes), 0u};
    pytyliki_native_ref_v1 first = pytyliki_native_arena_alloc_v1(&local, 3u, 1u);
    pytyliki_native_ref_v1 aligned = pytyliki_native_arena_alloc_v1(&local, 4u, 4u);
    assert(first == 0u);
    assert(aligned == 4u);
    assert(pytyliki_native_arena_resolve_v1(&local, aligned, 4u) == bytes + 4u);
    assert(pytyliki_native_arena_resolve_v1(&local, aligned, 5u) == NULL);
    assert(pytyliki_native_arena_alloc_v1(&local, 20u, 4u) == PYTYLIKI_NATIVE_REF_NONE);
}

static void test_sysv_identity_raw(void) {
    static const uint8_t expected_tail[] = {
        0x48u, 0x8Bu, 0x85u, 0xF8u, 0xFFu, 0xFFu, 0xFFu, 0xC9u, 0xC3u
    };
    build_identity();
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_OK);
    assert(output.size > sizeof(expected_tail));
    assert(contains_bytes(output.data, output.size,
                          expected_tail, (uint32_t)sizeof(expected_tail)));
    assert(report.status == PYTYLIKI_NATIVE_OK);
}

static void test_win64_identity_raw(void) {
    static const uint8_t expected_store[] = {
        0x48u, 0x89u, 0x8Du, 0xF8u, 0xFFu, 0xFFu, 0xFFu
    };
    build_identity();
    assert(compile(PYTYLIKI_NATIVE_ABI_WIN64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_OK);
    assert(contains_bytes(output.data, output.size,
                          expected_store, (uint32_t)sizeof(expected_store)));
}

static void test_rotate_and_ibt(void) {
    static const uint8_t ibt[] = {0xF3u, 0x0Fu, 0x1Eu, 0xFAu};
    static const uint8_t rol[] = {0x48u, 0xD3u, 0xC0u};
    build_rotate();
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 1u) == PYTYLIKI_NATIVE_OK);
    assert(memcmp(output.data, ibt, sizeof(ibt)) == 0);
    assert(contains_bytes(output.data, output.size, rol, sizeof(rol)));
}

static void test_elf64_output(void) {
    build_identity();
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_ELF64, 1u) == PYTYLIKI_NATIVE_OK);
    assert(output.data[0] == 0x7Fu && output.data[1] == 'E' &&
           output.data[2] == 'L' && output.data[3] == 'F');
    assert(output.data[4] == 2u && output.data[5] == 1u);
    assert(output.data[18] == 62u && output.data[19] == 0u);
    assert(output.data[60] == 7u);
    assert(report.status == PYTYLIKI_NATIVE_OK);
}

static void test_coff64_output(void) {
    build_identity();
    assert(compile(PYTYLIKI_NATIVE_ABI_WIN64,
                   PYTYLIKI_NATIVE_OBJECT_COFF64, 0u) == PYTYLIKI_NATIVE_OK);
    assert(output.data[0] == 0x64u && output.data[1] == 0x86u);
    assert(output.data[2] == 1u && output.data[3] == 0u);
    assert(memcmp(output.data + 20u, ".text", 5u) == 0);
}

static void test_relocation_ranges(void) {
    uint8_t field[4] = {0u, 0u, 0u, 0u};
    assert(pytyliki_native_apply_relocation_v1(
        field, sizeof(field), 0u, PYTYLIKI_NATIVE_RELOC_ELF_PC32,
        0x2000, 0x1000, 0) == PYTYLIKI_NATIVE_OK);
    assert(field[0] == 0x00u && field[1] == 0x10u &&
           field[2] == 0x00u && field[3] == 0x00u);
    assert(pytyliki_native_apply_relocation_v1(
        field, sizeof(field), 0u, PYTYLIKI_NATIVE_RELOC_COFF_REL32,
        0x2000, 0x1000, 0) == PYTYLIKI_NATIVE_OK);
    assert(field[0] == 0xFCu && field[1] == 0x0Fu);
    assert(pytyliki_native_apply_relocation_v1(
        field, sizeof(field), 0u, PYTYLIKI_NATIVE_RELOC_ELF_PC32,
        INT64_MAX, 0, 0) == PYTYLIKI_NATIVE_RELOCATION_RANGE);
}

static void test_wrap_and_saturating_add(void) {
    static const uint8_t add[] = {0x48u, 0x03u, 0x85u};
    static const uint8_t saturate[] = {
        0x4Du, 0x19u, 0xD2u, 0x4Cu, 0x09u, 0xD0u
    };
    build_add(PYTYLIKI_INTRINSIC_ADD_WRAP_U64, "add_wrap");
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_OK);
    assert(contains_bytes(output.data, output.size, add, sizeof(add)));

    build_add(PYTYLIKI_INTRINSIC_ADD_SAT_U64, "add_sat");
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_OK);
    assert(contains_bytes(output.data, output.size, saturate, sizeof(saturate)));
}

static void test_checked_add_is_not_guessed(void) {
    build_add(PYTYLIKI_INTRINSIC_ADD_CHECKED_U64, "add_checked");
    module.functions[0].return_type = PYTYLIKI_TYPE_RESULT_U64;
    module.functions[0].operations[0].result_type = PYTYLIKI_TYPE_RESULT_U64;
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_UNSUPPORTED);
    assert(strstr(report.message, "pure scalar") != NULL ||
           strstr(report.message, "return-call") != NULL);
}

static void test_invalid_scalar_types_are_rejected(void) {
    build_add(PYTYLIKI_INTRINSIC_ADD_WRAP_U64, "bad_add");
    module.functions[0].parameters[1].type = PYTYLIKI_TYPE_U32;
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_IR_INVALID);
}

static void test_small_output_buffer_is_rejected(void) {
    build_identity();
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    arena.used = 0u;
    output.data = object_memory;
    output.capacity = 1u;
    output.size = 99u;
    {
        pytyliki_native_options_v1 options = {
            PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
            PYTYLIKI_NATIVE_OBJECT_RAW,
            0u
        };
        assert(pytyliki_native_compile_module_v1(
            &module, &options, &arena, &output, &report) ==
            PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL);
        assert(output.size == 0u);
    }
}

static void test_source_pipeline(void) {
    static const char source[] =
        "module native.identity;\n"
        "target x86_64;\n"
        "fn identity(value: u64) -> u64 effects(pure) {\n"
        "    return value;\n"
        "}\n";
    pytyliki_native_options_v1 options = {
        PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
        PYTYLIKI_NATIVE_OBJECT_RAW,
        0u
    };
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    arena.used = 0u;
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);
    output.size = 0u;
    assert(pytyliki_native_compile_source_v1(
        source, sizeof(source) - 1u, &options, &arena, &output, &report) ==
        PYTYLIKI_NATIVE_OK);
    assert(output.size > 0u);
}

static void test_module_input_may_live_in_compiler_arena(void) {
    pytyliki_native_ref_v1 module_ref;
    pytyliki_source_module_v1 *stored;
    pytyliki_native_options_v1 options = {
        PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
        PYTYLIKI_NATIVE_OBJECT_RAW,
        0u
    };
    build_identity();
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    arena.used = 0u;
    module_ref = pytyliki_native_arena_alloc_v1(
        &arena, (uint32_t)sizeof(module),
        (uint32_t)_Alignof(pytyliki_source_module_v1));
    assert(module_ref != PYTYLIKI_NATIVE_REF_NONE);
    stored = (pytyliki_source_module_v1 *)pytyliki_native_arena_resolve_v1(
        &arena, module_ref, (uint32_t)sizeof(module));
    assert(stored != NULL);
    memcpy(stored, &module, sizeof(module));
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);
    output.size = 0u;
    assert(pytyliki_native_compile_module_v1(
        stored, &options, &arena, &output, &report) == PYTYLIKI_NATIVE_OK);
    assert(output.size > 0u);
}

static void test_explicit_unsupported_boundary(void) {
    build_identity();
    module.functions[0].return_type = PYTYLIKI_TYPE_RESULT_U64;
    assert(compile(PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
                   PYTYLIKI_NATIVE_OBJECT_RAW, 0u) == PYTYLIKI_NATIVE_UNSUPPORTED);
    assert(report.message[0] != '\0');
}



static void test_executable_api_rejects_out_of_scope_entries(void) {
    static const char wrong_name[] =
        "module native.bad_entry;\n"
        "target x86_64;\n"
        "fn start() -> u64 effects(pure) { return add.wrap(1, 2); }\n";
    static const char parameterized_main[] =
        "module native.bad_entry;\n"
        "target x86_64;\n"
        "fn main(value: u64) -> u64 effects(pure) { return value; }\n";
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);

    output.size = 0u;
    assert(pytyliki_native_compile_executable_v1(
        wrong_name, sizeof(wrong_name) - 1u,
        &arena, &output, &report) == PYTYLIKI_NATIVE_UNSUPPORTED);
    assert(output.size == 0u);
    assert(report.message[0] != '\\0');

    output.size = 0u;
    assert(pytyliki_native_compile_executable_v1(
        parameterized_main, sizeof(parameterized_main) - 1u,
        &arena, &output, &report) == PYTYLIKI_NATIVE_UNSUPPORTED);
    assert(output.size == 0u);
}

static void test_executable_api_enforces_source_and_output_bounds(void) {
    static char oversized_source[PYTYLIKI_SOURCE_MAX_BYTES + 1u];
    static const char source[] =
        "module native.small_output;\n"
        "target x86_64;\n"
        "fn main() -> u64 effects(pure) { return add.wrap(0, 0); }\n";
    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);
    output.size = 0u;

    assert(pytyliki_native_compile_executable_v1(
        oversized_source, sizeof(oversized_source),
        &arena, &output, &report) == PYTYLIKI_NATIVE_LIMIT_EXCEEDED);
    assert(output.size == 0u);

    output.capacity = 1u;
    assert(pytyliki_native_compile_executable_v1(
        source, sizeof(source) - 1u,
        &arena, &output, &report) == PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL);
    assert(output.size == 0u);
    output.capacity = (uint32_t)sizeof(object_memory);
}

#if defined(__linux__) && defined(__x86_64__)
static void test_linux_static_elf_executable_runs(void) {
    static const char source[] =
        "module native.executable_test;\n"
        "target x86_64;\n"
        "fn main() -> u64 effects(pure) {\n"
        "    return add.wrap(36, 1);\n"
        "}\n";
    char path[] = "/tmp/pytyliki-native-executable-XXXXXX";
    int descriptor;
    size_t offset = 0u;
    pid_t child;
    int child_status = 0;
    pytyliki_native_status_v1 status;

    arena.memory = arena_memory;
    arena.capacity = (uint32_t)sizeof(arena_memory);
    arena.used = 0u;
    output.data = object_memory;
    output.capacity = (uint32_t)sizeof(object_memory);
    output.size = 0u;
    status = pytyliki_native_compile_executable_v1(
        source, sizeof(source) - 1u, &arena, &output, &report);
    assert(status == PYTYLIKI_NATIVE_OK);
    assert(output.size > 176u);
    assert(output.data[0] == 0x7Fu && output.data[1] == 'E' &&
           output.data[2] == 'L' && output.data[3] == 'F');
    assert(output.data[4] == 2u && output.data[5] == 1u);
    assert(output.data[16] == 2u && output.data[17] == 0u);
    assert(output.data[18] == 62u && output.data[19] == 0u);
    assert(output.data[56] == 2u && output.data[57] == 0u);
    assert(output.data[68] == 5u); /* PT_LOAD is read/execute, never writable. */
    assert(output.data[124] == 6u); /* PT_GNU_STACK is read/write, not executable. */
    assert(report.status == PYTYLIKI_NATIVE_OK);

    descriptor = mkstemp(path);
    assert(descriptor >= 0);
    while (offset < output.size) {
        ssize_t written = write(descriptor, output.data + offset,
                                (size_t)output.size - offset);
        assert(written > 0);
        offset += (size_t)written;
    }
    assert(fchmod(descriptor, 0700) == 0);
    assert(close(descriptor) == 0);

    child = fork();
    assert(child >= 0);
    if (child == 0) {
        execl(path, path, (char *)NULL);
        _exit(127);
    }
    assert(waitpid(child, &child_status, 0) == child);
    assert(WIFEXITED(child_status));
    assert(WEXITSTATUS(child_status) == 37);
    assert(unlink(path) == 0);
}
#endif

int main(void) {
    test_arena_bounds();
    test_sysv_identity_raw();
    test_win64_identity_raw();
    test_rotate_and_ibt();
    test_elf64_output();
    test_coff64_output();
    test_relocation_ranges();
    test_wrap_and_saturating_add();
    test_checked_add_is_not_guessed();
    test_invalid_scalar_types_are_rejected();
    test_small_output_buffer_is_rejected();
    test_source_pipeline();
    test_module_input_may_live_in_compiler_arena();
    test_explicit_unsupported_boundary();
    test_executable_api_rejects_out_of_scope_entries();
    test_executable_api_enforces_source_and_output_bounds();
#if defined(__linux__) && defined(__x86_64__)
    test_linux_static_elf_executable_runs();
#endif
    puts("Pytyliki native compiler v1 tests passed");
    return 0;
}
