#include <pytyliki/kremniy_x86_64.h>
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_registers(void) {
 const kremniy_x86_64_instruction p[]={
  {KREMNIY_X86_64_MOV_REG_IMM64,0,0,INT64_C(0x1122334455667788)},
  {KREMNIY_X86_64_MOV_REG_REG,8,9,0},{KREMNIY_X86_64_XOR_REG_REG,7,7,0},
  {KREMNIY_X86_64_ADD_REG_REG,0,3,0},{KREMNIY_X86_64_SUB_REG_IMM32,0,0,1},
  {KREMNIY_X86_64_PUSH_REG,12,0,0},{KREMNIY_X86_64_POP_REG,12,0,0},
  {KREMNIY_X86_64_CALL_REG,0,0,0},{KREMNIY_X86_64_SYSCALL,0,0,0},
  {KREMNIY_X86_64_RET,0,0,0}};
 const uint8_t expected[]={0x48,0xB8,0x88,0x77,0x66,0x55,0x44,0x33,0x22,0x11,
  0x4D,0x89,0xC8,0x48,0x31,0xFF,0x48,0x01,0xD8,0x48,0x81,0xE8,1,0,0,0,
  0x41,0x54,0x41,0x5C,0xFF,0xD0,0x0F,0x05,0xC3};
 kremniy_x86_64_code c;
 assert(kremniy_x86_64_encode(p,sizeof(p)/sizeof(p[0]),&c)==KREMNIY_X86_64_OK);
 assert(c.size==sizeof(expected)&&memcmp(c.bytes,expected,sizeof(expected))==0);
 assert(strcmp(kremniy_x86_64_status_code(KREMNIY_X86_64_OK),"KREMNIY-X86-64-0000")==0);
}
static void test_addressing(void) {
 const kremniy_x86_64_instruction p[]={
  {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32,0,5,8},
  {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32,9,12,-16},
  {KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG,10,13,256},
  {KREMNIY_X86_64_LEA_REG_BASE_DISP32,8,4,32},
  {KREMNIY_X86_64_MOV_REG_RIP_DISP32,11,0,-4},
  {KREMNIY_X86_64_LEA_REG_RIP_DISP32,0,0,INT32_MAX},
  {KREMNIY_X86_64_JMP_REL32,0,0,-5},{KREMNIY_X86_64_CALL_REL32,0,0,16},
  {KREMNIY_X86_64_JZ_REL32,0,0,-128},{KREMNIY_X86_64_JNZ_REL32,0,0,127}};
 const uint8_t e[]={0x48,0x8B,0x85,8,0,0,0,0x4D,0x8B,0x8C,0x24,0xF0,0xFF,0xFF,0xFF,
  0x4D,0x89,0x95,0,1,0,0,0x4C,0x8D,0x84,0x24,0x20,0,0,0,
  0x4C,0x8B,0x1D,0xFC,0xFF,0xFF,0xFF,0x48,0x8D,0x05,0xFF,0xFF,0xFF,0x7F,
  0xE9,0xFB,0xFF,0xFF,0xFF,0xE8,0x10,0,0,0,0x0F,0x84,0x80,0xFF,0xFF,0xFF,
  0x0F,0x85,0x7F,0,0,0};
 kremniy_x86_64_code c;
 assert(kremniy_x86_64_encode(p,sizeof(p)/sizeof(p[0]),&c)==KREMNIY_X86_64_OK);
 assert(c.size==sizeof(e)&&memcmp(c.bytes,e,sizeof(e))==0);
}
static void test_errors_are_transactional(void) {
 kremniy_x86_64_code c,before;
 kremniy_x86_64_instruction i={KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32,0,16,0};
 memset(&c,0xA5,sizeof(c)); before=c;
 assert(kremniy_x86_64_encode(&i,1,&c)==KREMNIY_X86_64_INVALID_REGISTER);
 assert(memcmp(&c,&before,sizeof(c))==0);
 i=(kremniy_x86_64_instruction){KREMNIY_X86_64_CALL_REL32,0,0,(int64_t)INT32_MAX+1};
 assert(kremniy_x86_64_encode(&i,1,&c)==KREMNIY_X86_64_IMMEDIATE_RANGE);
 assert(memcmp(&c,&before,sizeof(c))==0);
 i=(kremniy_x86_64_instruction){KREMNIY_X86_64_JMP_REL32,1,0,0};
 assert(kremniy_x86_64_encode(&i,1,&c)==KREMNIY_X86_64_INVALID_ARGUMENT);
 assert(memcmp(&c,&before,sizeof(c))==0);
 i=(kremniy_x86_64_instruction){KREMNIY_X86_64_MOV_REG_RIP_DISP32,0,1,0};
 assert(kremniy_x86_64_encode(&i,1,&c)==KREMNIY_X86_64_INVALID_ARGUMENT);
 assert(memcmp(&c,&before,sizeof(c))==0);
}
static void test_bounds(void) {
 kremniy_x86_64_instruction p[]={
  {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32,0,5,INT32_MIN},
  {KREMNIY_X86_64_JZ_REL32,0,0,INT32_MAX}};
 kremniy_x86_64_instruction bad={KREMNIY_X86_64_CALL_REL32,0,0,(int64_t)INT32_MIN-1};
 kremniy_x86_64_instruction many[KREMNIY_X86_64_MAX_INSTRUCTIONS+1u];
 kremniy_x86_64_code c; size_t n;
 assert(kremniy_x86_64_encode(p,2,&c)==KREMNIY_X86_64_OK);
 assert(kremniy_x86_64_encode(&bad,1,&c)==KREMNIY_X86_64_IMMEDIATE_RANGE);
 for(n=0;n<KREMNIY_X86_64_MAX_INSTRUCTIONS+1u;++n)
  many[n]=(kremniy_x86_64_instruction){KREMNIY_X86_64_NOP,0,0,0};
 assert(kremniy_x86_64_encode(many,KREMNIY_X86_64_MAX_INSTRUCTIONS+1u,&c)==KREMNIY_X86_64_LIMIT_EXCEEDED);
 assert(kremniy_x86_64_encode(NULL,0,&c)==KREMNIY_X86_64_LIMIT_EXCEEDED);
 assert(kremniy_x86_64_encode(NULL,1,&c)==KREMNIY_X86_64_INVALID_ARGUMENT);
 assert(kremniy_x86_64_encode(NULL,0,NULL)==KREMNIY_X86_64_INVALID_ARGUMENT);
}

static void test_all_gpr_register_pairs(void) {
    static const struct {
        kremniy_x86_64_opcode opcode;
        uint8_t machine_opcode;
    } cases[] = {
        {KREMNIY_X86_64_MOV_REG_REG, 0x89u},
        {KREMNIY_X86_64_XOR_REG_REG, 0x31u},
        {KREMNIY_X86_64_ADD_REG_REG, 0x01u},
        {KREMNIY_X86_64_SUB_REG_REG, 0x29u},
        {KREMNIY_X86_64_CMP_REG_REG, 0x39u},
        {KREMNIY_X86_64_TEST_REG_REG, 0x85u}
    };
    kremniy_x86_64_code code;
    size_t case_index;
    uint8_t destination;
    uint8_t source;

    for (case_index = 0u; case_index < sizeof(cases) / sizeof(cases[0]); ++case_index) {
        for (destination = 0u; destination < 16u; ++destination) {
            for (source = 0u; source < 16u; ++source) {
                const kremniy_x86_64_instruction instruction = {
                    cases[case_index].opcode, destination, source, 0
                };
                const uint8_t expected[] = {
                    (uint8_t)(0x48u | (source >= 8u ? 0x04u : 0u) |
                                      (destination >= 8u ? 0x01u : 0u)),
                    cases[case_index].machine_opcode,
                    (uint8_t)(0xC0u | ((source & 7u) << 3u) | (destination & 7u))
                };

                assert(kremniy_x86_64_encode(&instruction, 1u, &code) ==
                       KREMNIY_X86_64_OK);
                assert(code.size == sizeof(expected));
                assert(memcmp(code.bytes, expected, sizeof(expected)) == 0);
            }
        }
    }
}

static void test_all_gpr_memory_base_pairs(void) {
    static const struct {
        kremniy_x86_64_opcode opcode;
        uint8_t machine_opcode;
    } cases[] = {
        {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 0x8Bu},
        {KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG, 0x89u},
        {KREMNIY_X86_64_LEA_REG_BASE_DISP32, 0x8Du}
    };
    kremniy_x86_64_code code;
    size_t case_index;
    uint8_t data_register;
    uint8_t base_register;

    for (case_index = 0u; case_index < sizeof(cases) / sizeof(cases[0]); ++case_index) {
        for (data_register = 0u; data_register < 16u; ++data_register) {
            for (base_register = 0u; base_register < 16u; ++base_register) {
                const int needs_sib = (base_register & 7u) == 4u;
                const kremniy_x86_64_instruction instruction = {
                    cases[case_index].opcode, data_register, base_register, -4
                };
                uint8_t expected[8];
                size_t expected_size = 0u;

                expected[expected_size++] = (uint8_t)(0x48u |
                    (data_register >= 8u ? 0x04u : 0u) |
                    (base_register >= 8u ? 0x01u : 0u));
                expected[expected_size++] = cases[case_index].machine_opcode;
                expected[expected_size++] = (uint8_t)(0x80u |
                    ((data_register & 7u) << 3u) |
                    (needs_sib ? 0x04u : (base_register & 7u)));
                if (needs_sib) expected[expected_size++] = 0x24u;
                expected[expected_size++] = 0xFCu;
                expected[expected_size++] = 0xFFu;
                expected[expected_size++] = 0xFFu;
                expected[expected_size++] = 0xFFu;

                assert(kremniy_x86_64_encode(&instruction, 1u, &code) ==
                       KREMNIY_X86_64_OK);
                assert(code.size == expected_size);
                assert(memcmp(code.bytes, expected, expected_size) == 0);
            }
        }
    }
}

int main(void) {
 kremniy_x86_64_instruction bad={(kremniy_x86_64_opcode)255,0,0,0};
 kremniy_x86_64_code c;
 test_registers(); test_addressing(); test_errors_are_transactional(); test_bounds(); test_all_gpr_register_pairs(); test_all_gpr_memory_base_pairs();
 assert(kremniy_x86_64_encode(&bad,1,&c)==KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION);
 puts("Pytyliki KREMNIY x86-64 encoder tests passed");
 return 0;
}
