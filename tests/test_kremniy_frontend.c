#include "kremniy_frontend.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char valid_source[] =
    "module test.boot\n"
    "target x86_64 {\n"
    " isa x86_64; abi sysv64; model LP64; endian little;\n"
    " mode freestanding; no_alloc;\n"
    "}\n"
    "type Header = struct align(8) {\n"
    " magic: u32 @offset(0);\n"
    " version: u16 @offset(4);\n"
    " flags: u16 @offset(6);\n"
    " address: u64 @offset(8);\n"
    "};\n"
    "contract size_ok: sizeof(Header) == 16;\n"
    "contract align_ok: alignof(Header) == 8;\n"
    "contract offset_ok: offsetof(Header, flags) == 6;\n"
    "type Queue = [4] u16;\n" +
    "contract explicit_assert: static_assert(sizeof(Header) >= 16);\n" +
    "contract array_size: sizeof(Queue) == 8;\n";

static const char invalid_assert[] =
    "module test.fail\n"
    "target x86_64 { isa x86_64; abi sysv64; model LP64; endian little; mode freestanding; no_alloc; }\n"
    "type Value = struct { item: u32 @offset(0); };\n"
    "contract wrong_size: static_assert(sizeof(Value) == 8);\n";

static const char invalid_unknown_field[] =
    "module test.bad\n"
    "target x86_64 { isa x86_64; abi sysv64; model LP64; endian little; mode freestanding; no_alloc; }\n"
    "type Value = struct { item: u32 @offset(0); };\n"
    "contract bad_field: offsetof(Value, missing) == 0;\n";

static const char invalid_target[] =
    "module test.target\n"
    "target aarch64 { isa aarch64; abi sysv64; model LP64; endian little; mode freestanding; no_alloc; }\n";

int main(void) {
    kremniy_report_v1 report;
    assert(kremniy_validate_source(valid_source, sizeof(valid_source) - 1u,
                                   &report) == KREMNIY_OK);
    assert(report.type_count == 1u);
    assert(report.contract_count == 5u);

    assert(kremniy_validate_source(invalid_assert, sizeof(invalid_assert) - 1u,
                                   &report) == KREMNIY_STATIC_ASSERT_FAILED);
    assert(kremniy_validate_source(invalid_unknown_field,
                                   sizeof(invalid_unknown_field) - 1u,
                                   &report) == KREMNIY_UNKNOWN_FIELD);
    assert(kremniy_validate_source(invalid_target, sizeof(invalid_target) - 1u,
                                   &report) == KREMNIY_UNSUPPORTED_TARGET);
    assert(kremniy_validate_source(NULL, 0u, &report) ==
           KREMNIY_INVALID_ARGUMENT);
    assert(kremniy_validate_source(valid_source, sizeof(valid_source) - 1u,
                                   NULL) == KREMNIY_INVALID_ARGUMENT);

    puts("Pytyliki KREMNIY frontend v1 tests passed");
    return 0;
}
