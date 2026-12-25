#include <pytyliki/kremniy_x86_64.h>
#include <limits.h>
#include <string.h>

static int append_byte(kremniy_x86_64_code *o, uint8_t v) {
    if (o->size >= KREMNIY_X86_64_MAX_CODE_BYTES) return 0;
    o->bytes[o->size++] = v; return 1;
}
static int append_u32(kremniy_x86_64_code *o, uint32_t v) {
    return append_byte(o,(uint8_t)v) && append_byte(o,(uint8_t)(v>>8u)) &&
           append_byte(o,(uint8_t)(v>>16u)) && append_byte(o,(uint8_t)(v>>24u));
}
static int append_u64(kremniy_x86_64_code *o, uint64_t v) {
    return append_u32(o,(uint32_t)v) && append_u32(o,(uint32_t)(v>>32u));
}
static int valid_register(uint8_t v) { return v <= 15u; }
static int append_rex(kremniy_x86_64_code *o,uint8_t reg,uint8_t rm) {
    uint8_t rex=UINT8_C(0x48);
    if(reg>=8u) rex|=UINT8_C(0x04);
    if(rm>=8u) rex|=UINT8_C(0x01);
    return append_byte(o,rex);
}
static int append_modrm_registers(kremniy_x86_64_code *o,uint8_t reg,uint8_t rm) {
    return append_byte(o,(uint8_t)(UINT8_C(0xC0)|((reg&7u)<<3u)|(rm&7u)));
}
/* Deterministic mod=10 disp32 addressing; RSP/R12 require a SIB byte. */
static int append_base_displacement(kremniy_x86_64_code *o,uint8_t reg_field,
                                    uint8_t base,int32_t displacement) {
    const uint8_t low=(uint8_t)(base&7u), rm=low==4u?4u:low;
    if(!append_byte(o,(uint8_t)(UINT8_C(0x80)|((reg_field&7u)<<3u)|rm))) return 0;
    if(low==4u && !append_byte(o,(uint8_t)(UINT8_C(0x20)|low))) return 0;
    return append_u32(o,(uint32_t)displacement);
}
static int append_rip_displacement(kremniy_x86_64_code *o,uint8_t field,int32_t d) {
    return append_byte(o,(uint8_t)(((field&7u)<<3u)|UINT8_C(0x05))) &&
           append_u32(o,(uint32_t)d);
}
static int int32_range(int64_t v) { return v>=INT32_MIN && v<=INT32_MAX; }

static kremniy_x86_64_status encode_memory(
 const kremniy_x86_64_instruction *i,kremniy_x86_64_code *o) {
    uint8_t op; const uint8_t d=i->destination,b=i->source;
    if(!valid_register(d)||!valid_register(b)) return KREMNIY_X86_64_INVALID_REGISTER;
    if(!int32_range(i->immediate)) return KREMNIY_X86_64_IMMEDIATE_RANGE;
    switch(i->opcode) {
    case KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32: op=0x8B; break;
    case KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG: op=0x89; break;
    case KREMNIY_X86_64_LEA_REG_BASE_DISP32: op=0x8D; break;
    default: return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }
    return append_rex(o,d,b)&&append_byte(o,op)&&
        append_base_displacement(o,d,b,(int32_t)i->immediate)
        ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
}
static kremniy_x86_64_status encode_rip(
 const kremniy_x86_64_instruction *i,kremniy_x86_64_code *o) {
    const uint8_t d=i->destination;
    const uint8_t op=i->opcode==KREMNIY_X86_64_MOV_REG_RIP_DISP32?0x8B:0x8D;
    if(i->source!=0u) return KREMNIY_X86_64_INVALID_ARGUMENT;
    if(!valid_register(d)) return KREMNIY_X86_64_INVALID_REGISTER;
    if(!int32_range(i->immediate)) return KREMNIY_X86_64_IMMEDIATE_RANGE;
    return append_rex(o,d,0u)&&append_byte(o,op)&&
        append_rip_displacement(o,d,(int32_t)i->immediate)
        ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
}
static kremniy_x86_64_status encode_branch(
 const kremniy_x86_64_instruction *i,kremniy_x86_64_code *o) {
    if(i->destination!=0u||i->source!=0u) return KREMNIY_X86_64_INVALID_ARGUMENT;
    if(!int32_range(i->immediate)) return KREMNIY_X86_64_IMMEDIATE_RANGE;
    switch(i->opcode) {
    case KREMNIY_X86_64_JMP_REL32:
        if(!append_byte(o,0xE9)) return KREMNIY_X86_64_LIMIT_EXCEEDED; break;
    case KREMNIY_X86_64_CALL_REL32:
        if(!append_byte(o,0xE8)) return KREMNIY_X86_64_LIMIT_EXCEEDED; break;
    case KREMNIY_X86_64_JZ_REL32:
    case KREMNIY_X86_64_JNZ_REL32:
        if(!append_byte(o,0x0F)||!append_byte(o,
            i->opcode==KREMNIY_X86_64_JZ_REL32?0x84:0x85))
            return KREMNIY_X86_64_LIMIT_EXCEEDED; break;
    default: return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }
    return append_u32(o,(uint32_t)(int32_t)i->immediate)
        ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
}
static kremniy_x86_64_status encode_one(
 const kremniy_x86_64_instruction *i,kremniy_x86_64_code *o) {
    const uint8_t d=i->destination,s=i->source;
    switch(i->opcode) {
    case KREMNIY_X86_64_NOP: case KREMNIY_X86_64_RET:
    case KREMNIY_X86_64_INT3: case KREMNIY_X86_64_LEAVE:
        if(d||s||i->immediate) return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(o,i->opcode==KREMNIY_X86_64_NOP?0x90:
          i->opcode==KREMNIY_X86_64_RET?0xC3:
          i->opcode==KREMNIY_X86_64_INT3?0xCC:0xC9)
          ? KREMNIY_X86_64_OK:KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_SYSCALL:
        if(d||s||i->immediate) return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(o,0x0F)&&append_byte(o,0x05)
          ? KREMNIY_X86_64_OK:KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_PUSH_REG: case KREMNIY_X86_64_POP_REG:
        if(s||i->immediate) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if(!valid_register(d)) return KREMNIY_X86_64_INVALID_REGISTER;
        if((d>=8u&&!append_byte(o,0x41))||
          !append_byte(o,(uint8_t)((i->opcode==KREMNIY_X86_64_PUSH_REG?0x50:0x58)+(d&7u))))
          return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_IMM64:
        if(s) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if(!valid_register(d)) return KREMNIY_X86_64_INVALID_REGISTER;
        if(!append_byte(o,(uint8_t)(0x48|(d>=8u?1u:0u)))||
          !append_byte(o,(uint8_t)(0xB8+(d&7u)))||
          !append_u64(o,(uint64_t)i->immediate)) return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_REG: case KREMNIY_X86_64_XOR_REG_REG:
    case KREMNIY_X86_64_ADD_REG_REG: case KREMNIY_X86_64_SUB_REG_REG:
    case KREMNIY_X86_64_CMP_REG_REG: case KREMNIY_X86_64_TEST_REG_REG:
        if(i->immediate) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if(!valid_register(d)||!valid_register(s)) return KREMNIY_X86_64_INVALID_REGISTER;
        if(!append_rex(o,s,d)||
          !append_byte(o,i->opcode==KREMNIY_X86_64_MOV_REG_REG?0x89:
            i->opcode==KREMNIY_X86_64_XOR_REG_REG?0x31:
            i->opcode==KREMNIY_X86_64_ADD_REG_REG?0x01:
            i->opcode==KREMNIY_X86_64_SUB_REG_REG?0x29:
            i->opcode==KREMNIY_X86_64_CMP_REG_REG?0x39:0x85)||
          !append_modrm_registers(o,s,d)) return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_ADD_REG_IMM32: case KREMNIY_X86_64_SUB_REG_IMM32:
        if(s) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if(!valid_register(d)) return KREMNIY_X86_64_INVALID_REGISTER;
        if(!int32_range(i->immediate)) return KREMNIY_X86_64_IMMEDIATE_RANGE;
        if(!append_byte(o,(uint8_t)(0x48|(d>=8u?1u:0u)))||!append_byte(o,0x81)||
          !append_byte(o,(uint8_t)((i->opcode==KREMNIY_X86_64_ADD_REG_IMM32?0xC0:0xE8)+(d&7u)))||
          !append_u32(o,(uint32_t)(int32_t)i->immediate)) return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_JMP_REG: case KREMNIY_X86_64_CALL_REG:
        if(s||i->immediate) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if(!valid_register(d)) return KREMNIY_X86_64_INVALID_REGISTER;
        if((d>=8u&&!append_byte(o,0x41))||!append_byte(o,0xFF)||
          !append_byte(o,(uint8_t)((i->opcode==KREMNIY_X86_64_CALL_REG?0xD0:0xE0)+(d&7u))))
          return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32:
    case KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG:
    case KREMNIY_X86_64_LEA_REG_BASE_DISP32: return encode_memory(i,o);
    case KREMNIY_X86_64_MOV_REG_RIP_DISP32:
    case KREMNIY_X86_64_LEA_REG_RIP_DISP32: return encode_rip(i,o);
    case KREMNIY_X86_64_JMP_REL32: case KREMNIY_X86_64_CALL_REL32:
    case KREMNIY_X86_64_JZ_REL32: case KREMNIY_X86_64_JNZ_REL32:
        return encode_branch(i,o);
    default: return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }
}
kremniy_x86_64_status kremniy_x86_64_encode(
 const kremniy_x86_64_instruction *instructions,size_t count,
 kremniy_x86_64_code *output) {
    kremniy_x86_64_code temp; size_t n;
    if(!output||(count&&!instructions)) return KREMNIY_X86_64_INVALID_ARGUMENT;
    if(!count||count>KREMNIY_X86_64_MAX_INSTRUCTIONS) return KREMNIY_X86_64_LIMIT_EXCEEDED;
    memset(&temp,0,sizeof(temp));
    for(n=0;n<count;++n) {
        kremniy_x86_64_status st=encode_one(&instructions[n],&temp);
        if(st!=KREMNIY_X86_64_OK) return st;
    }
    *output=temp; return KREMNIY_X86_64_OK;
}
const char *kremniy_x86_64_status_code(kremniy_x86_64_status status) {
    static const char *const codes[]={
      "KREMNIY-X86-64-0000","KREMNIY-X86-64-0001","KREMNIY-X86-64-0002",
      "KREMNIY-X86-64-0003","KREMNIY-X86-64-0004","KREMNIY-X86-64-0005"};
    return (unsigned)status<sizeof(codes)/sizeof(codes[0])
      ? codes[(unsigned)status]:"KREMNIY-X86-64-UNKNOWN";
}
