#include "pytyliki_source.h"
#include "pytyliki_tir.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char source[] =
    "module core.tir;\n"
    "target x86_64;\n"
    "fn add(left: i64, right: i64) -> i64 effects(pure) {\n"
    "    return i64.add(left, right);\n"
    "}\n"
    "fn chained(left: i64, right: i64) -> i64 effects(pure) {\n"
    "    let total: i64 = i64.add(left, right);\n"
    "    return i64.sub(total, right);\n"
    "}\n";

static pytyliki_source_module_v1 source_module;
static pytyliki_source_report_v1 source_report;
static pytyliki_tir_module_v1 typed_module;
static pytyliki_tir_report_v1 tir_report;

static void test_builds_and_verifies_typed_ir(void) {
    assert(pytyliki_source_parse_v1(source, strlen(source),
                                    &source_module, &source_report) ==
           PYTYLIKI_SOURCE_OK);
    assert(pytyliki_tir_build_v1(&source_module, strlen(source),
                                 &typed_module, &tir_report) ==
           PYTYLIKI_TIR_OK);
    assert(typed_module.abi_version == PYTYLIKI_TIR_ABI_V1);
    assert(strcmp(typed_module.module_name, "core.tir") == 0);
    assert(typed_module.function_count == 2u);
    assert(typed_module.instruction_count == 3u);
    assert(typed_module.functions[0].instructions[0].opcode ==
           PYTYLIKI_TIR_OP_INTRINSIC);
    assert(typed_module.functions[0].instructions[0].intrinsic_id ==
           PYTYLIKI_INTRINSIC_I64_ADD);
    assert(typed_module.functions[0].instructions[0].flags ==
           PYTYLIKI_TIR_FLAG_RETURN_RESULT);
    assert(typed_module.functions[1].instructions[0].result_slot == 2u);
    assert(typed_module.functions[1].instructions[1].opcode ==
           PYTYLIKI_TIR_OP_INTRINSIC);
    assert(pytyliki_tir_verify_v1(&typed_module, &tir_report) ==
           PYTYLIKI_TIR_OK);
}

static void test_verifier_rejects_mistyped_operand(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[0].instructions[0].operands[0].type =
        (uint32_t)PYTYLIKI_TYPE_U64;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_TYPE);
    assert(tir_report.message[0] != '\0');
}

static void test_verifier_rejects_undefined_slot(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[0].instructions[0].operands[0].slot = 99u;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_OPERAND);
}

static void test_verifier_rejects_invalid_source_span(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[0].instructions[0].span.byte_offset = UINT32_MAX;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_SPAN);
}


static void test_verifier_rejects_duplicate_functions(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    (void)snprintf(invalid.functions[1].name,
                   sizeof(invalid.functions[1].name), "%s",
                   invalid.functions[0].name);
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_NAME);
}

static void test_verifier_rejects_invalid_unused_local_type(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[1].local_types[0] =
        (uint32_t)PYTYLIKI_TYPE_INVALID;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_TYPE);
}

static void test_verifier_rejects_unknown_effect_bits(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[0].effects |= UINT32_C(1) << 30u;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_EFFECT);
}

static void test_verifier_rejects_reserved_operand_bits(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    invalid.functions[0].instructions[0].operands[0].reserved = 1u;
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_BAD_OPERAND);
}

static void test_verifier_rejects_unterminated_module_target(void) {
    pytyliki_tir_module_v1 invalid = typed_module;
    memset(invalid.target, 'x', sizeof(invalid.target));
    assert(pytyliki_tir_verify_v1(&invalid, &tir_report) ==
           PYTYLIKI_TIR_LIMIT_EXCEEDED);
}

int main(void) {
    test_builds_and_verifies_typed_ir();
    test_verifier_rejects_mistyped_operand();
    test_verifier_rejects_undefined_slot();
    test_verifier_rejects_invalid_source_span();
    test_verifier_rejects_duplicate_functions();
    test_verifier_rejects_invalid_unused_local_type();
    test_verifier_rejects_unknown_effect_bits();
    test_verifier_rejects_reserved_operand_bits();
    test_verifier_rejects_unterminated_module_target();
    puts("Pytyliki typed IR v1 tests passed");
    return 0;
}
