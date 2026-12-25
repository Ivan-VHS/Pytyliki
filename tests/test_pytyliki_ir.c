#include "pytyliki_ir.h"
#include "pytyliki_source.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char source_text[] =
    "module compiler.ir_test;\n"
    "target x86_64;\n"
    "fn checked_sum(left: u64, right: u64) -> result_u64 effects(pure) {\n"
    "    return checked.add_u64(left, right);\n"
    "}\n"
    "fn compose(left: u64, right: u64) -> result_u64 effects(pure) {\n"
    "    let total: result_u64 = checked_sum(left, right);\n"
    "    return total;\n"
    "}\n"
    "comptime fn generated() -> const_bytes effects(comptime) {\n"
    "    return comptime.repeat_u8(0xA5, 3);\n"
    "}\n";

static pytyliki_source_module_v1 module;
static pytyliki_source_report_v1 source_report;
static pytyliki_ir_report_v1 ir_report;
static char first_output[PYTYLIKI_IR_MAX_OUTPUT_BYTES];
static char second_output[PYTYLIKI_IR_MAX_OUTPUT_BYTES];

int main(void) {
    pytyliki_source_status_v1 source_status;
    pytyliki_ir_status_v1 ir_status;

    source_status = pytyliki_source_parse_v1(
        source_text, sizeof(source_text) - 1u, &module, &source_report);
    assert(source_status == PYTYLIKI_SOURCE_OK);

    ir_status = pytyliki_ir_emit_v1(
        &module, first_output, sizeof(first_output), &ir_report);
    assert(ir_status == PYTYLIKI_IR_OK);
    assert(ir_report.bytes_written > 0u);
    assert(strstr(first_output, "; Pytyliki typed SSA IR v1") != NULL);
    assert(strstr(first_output, "fn @checked_sum(%arg0: u64, %arg1: u64)") != NULL);
    assert(strstr(first_output, "call @checked.add_u64(%arg0, %arg1)") != NULL);
    assert(strstr(first_output, "%v0 = call @checked_sum(%arg0, %arg1)") != NULL);
    assert(strstr(first_output, "ret %v0") != NULL);
    assert(strstr(first_output, "constant const_bytes [3] a5, a5, a5") != NULL);

    ir_status = pytyliki_ir_emit_v1(
        &module, second_output, sizeof(second_output), &ir_report);
    assert(ir_status == PYTYLIKI_IR_OK);
    assert(ir_report.bytes_written == strlen(first_output));
    assert(memcmp(first_output, second_output, ir_report.bytes_written) == 0);

    ir_status = pytyliki_ir_emit_v1(&module, second_output, 8u, &ir_report);
    assert(ir_status == PYTYLIKI_IR_OUTPUT_LIMIT);
    assert(strcmp(pytyliki_ir_status_code_v1(ir_status),
                  "PYT-IR-E0003") == 0);

    {
        uint32_t saved_count = module.functions[0].operation_count;
        module.functions[0].operation_count =
            PYTYLIKI_SOURCE_MAX_OPERATIONS + 1u;
        ir_status = pytyliki_ir_emit_v1(
            &module, second_output, sizeof(second_output), &ir_report);
        assert(ir_status == PYTYLIKI_IR_INVALID_MODULE);
        module.functions[0].operation_count = saved_count;
    }

    puts("PASS: Pytyliki typed SSA IR lowering and deterministic output");
    return 0;
}
