#include "kremniy_frontend.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#define KREMNIY_MAX_TYPES 16u
#define KREMNIY_MAX_FIELDS 64u
#define KREMNIY_MAX_REGIONS 32u
#define KREMNIY_MAX_IRQS 32u
#define KREMNIY_MAX_BARRIERS 16u
#define KREMNIY_NAME_CAP 32u

typedef enum {
    TOKEN_EOF = 0,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_PUNCTUATION
} token_kind;

typedef struct {
    token_kind kind;
    const char *start;
    size_t length;
    uint64_t number;
    uint32_t line;
    uint32_t column;
} token;

typedef struct {
    char name[KREMNIY_NAME_CAP];
    pl_layout_type_v1 layout;
    pl_layout_field_v1 fields[KREMNIY_MAX_FIELDS];
} type_record;

typedef enum {
    ADDRESS_PHYS = 1,
    ADDRESS_VIRT,
    ADDRESS_MMIO,
    ADDRESS_PORT,
    ADDRESS_DMA
} address_domain;

typedef enum {
    PERMISSION_RO = 1,
    PERMISSION_RW,
    PERMISSION_RX,
    PERMISSION_DEVICE_R,
    PERMISSION_DEVICE_RW
} region_permission;

typedef struct {
    char name[KREMNIY_NAME_CAP];
    address_domain domain;
    region_permission permission;
    uint64_t base;
    uint64_t size;
    uint64_t end;
    uint32_t access_size;
    uint32_t alignment;
} region_record;

typedef struct {
    char name[KREMNIY_NAME_CAP];
    uint32_t vector;
} irq_record;

typedef struct {
    const char *source;
    size_t length;
    size_t position;
    uint32_t line;
    uint32_t column;
    token current;
    kremniy_report_v1 *report;
    type_record types[KREMNIY_MAX_TYPES];
    region_record regions[KREMNIY_MAX_REGIONS];
    irq_record irqs[KREMNIY_MAX_IRQS];
    uint32_t barrier_orders[KREMNIY_MAX_BARRIERS];
    uint32_t type_count;
    uint32_t region_count;
    uint32_t irq_count;
    uint32_t barrier_count;
    uint32_t contract_count;
    kremniy_status status;
} parser;

static int is_space(char value) {
    return value == ' ' || value == '\t' || value == '\r' ||
           value == '\v' || value == '\f';
}

static int is_alpha(char value) {
    return (value >= 'a' && value <= 'z') ||
           (value >= 'A' && value <= 'Z') || value == '_';
}

static int is_digit(char value) {
    return value >= '0' && value <= '9';
}

static int is_hex_digit(char value) {
    return is_digit(value) || (value >= 'a' && value <= 'f') ||
           (value >= 'A' && value <= 'F');
}

static int hex_value(char value) {
    if (value >= '0' && value <= '9') return value - '0';
    if (value >= 'a' && value <= 'f') return value - 'a' + 10;
    return value - 'A' + 10;
}

static int parser_fail(parser *state, kremniy_status status,
                       const char *message) {
    if (state->status != KREMNIY_OK) return 0;
    state->status = status;
    state->report->status = (uint32_t)status;
    state->report->line = state->current.line;
    state->report->column = state->current.column;
    (void)snprintf(state->report->message,
                   sizeof(state->report->message), "%s", message);
    return 0;
}

static int lex_next(parser *state) {
    token next;
    uint64_t number = 0u;
    unsigned base = 10u;
    size_t digits = 0u;

    for (;;) {
        if (state->position >= state->length) break;
        if (is_space(state->source[state->position])) {
            ++state->position;
            ++state->column;
            continue;
        }
        if (state->source[state->position] == '\n') {
            ++state->position;
            ++state->line;
            state->column = 1u;
            continue;
        }
        if (state->source[state->position] == '#') {
            while (state->position < state->length &&
                   state->source[state->position] != '\n') {
                ++state->position;
                ++state->column;
            }
            continue;
        }
        break;
    }

    memset(&next, 0, sizeof(next));
    next.start = state->source + state->position;
    next.line = state->line;
    next.column = state->column;

    if (state->position >= state->length) {
        next.kind = TOKEN_EOF;
        state->current = next;
        return 1;
    }

    if (is_alpha(state->source[state->position])) {
        next.kind = TOKEN_IDENTIFIER;
        while (state->position < state->length) {
            char value = state->source[state->position];
            if (!is_alpha(value) && !is_digit(value)) break;
            ++state->position;
            ++state->column;
            ++next.length;
        }
        state->current = next;
        return 1;
    }

    if (is_digit(state->source[state->position])) {
        next.kind = TOKEN_NUMBER;
        if (state->source[state->position] == '0' &&
            state->position + 1u < state->length &&
            (state->source[state->position + 1u] == 'x' ||
             state->source[state->position + 1u] == 'X')) {
            base = 16u;
            state->position += 2u;
            state->column += 2u;
        }
        while (state->position < state->length) {
            char value = state->source[state->position];
            unsigned digit;
            if (base == 16u) {
                if (!is_hex_digit(value)) break;
                digit = (unsigned)hex_value(value);
            } else {
                if (!is_digit(value)) break;
                digit = (unsigned)(value - '0');
            }
            if (number > (UINT64_MAX - digit) / base)
                return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                                   "integer literal overflows uint64");
            number = number * base + digit;
            ++digits;
            ++state->position;
            ++state->column;
            ++next.length;
        }
        if (digits == 0u)
            return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                               "hexadecimal literal requires digits");
        next.number = number;
        state->current = next;
        return 1;
    }

    next.kind = TOKEN_PUNCTUATION;
    next.length = 1u;
    if (state->position + 1u < state->length &&
        ((state->source[state->position] == '=' &&
          state->source[state->position + 1u] == '=') ||
         (state->source[state->position] == '!' &&
          state->source[state->position + 1u] == '=') ||
         (state->source[state->position] == '<' &&
          state->source[state->position + 1u] == '=') ||
         (state->source[state->position] == '>' &&
          state->source[state->position + 1u] == '='))) {
        next.length = 2u;
    }
    if (state->source[state->position] != '{' &&
        state->source[state->position] != '}' &&
        state->source[state->position] != ';' &&
        state->source[state->position] != ':' &&
        state->source[state->position] != '@' &&
        state->source[state->position] != '(' &&
        state->source[state->position] != ')' &&
        state->source[state->position] != ',' &&
        state->source[state->position] != '[' &&
        state->source[state->position] != ']' &&
        state->source[state->position] != '.' &&
        state->source[state->position] != '<' &&
        state->source[state->position] != '>' &&
        state->source[state->position] != '=' &&
        state->source[state->position] != '!') {
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "unsupported character in source");
    }
    state->position += next.length;
    state->column += (uint32_t)next.length;
    state->current = next;
    return 1;
}

static int advance(parser *state) {
    return lex_next(state);
}

static int token_is(const token *value, const char *text) {
    size_t length = strlen(text);
    return value->kind == TOKEN_IDENTIFIER &&
           value->length == length &&
           memcmp(value->start, text, length) == 0;
}

static int punctuation_is(const token *value, const char *text) {
    size_t length = strlen(text);
    return value->kind == TOKEN_PUNCTUATION &&
           value->length == length &&
           memcmp(value->start, text, length) == 0;
}

static int accept_keyword(parser *state, const char *keyword) {
    if (!token_is(&state->current, keyword)) return 0;
    return advance(state);
}

static int expect_keyword(parser *state, const char *keyword) {
    if (!token_is(&state->current, keyword))
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "unexpected keyword or identifier");
    return advance(state);
}

static int accept_punctuation(parser *state, const char *punctuation) {
    if (!punctuation_is(&state->current, punctuation)) return 0;
    return advance(state);
}

static int expect_punctuation(parser *state, const char *punctuation) {
    if (!punctuation_is(&state->current, punctuation))
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "unexpected punctuation");
    return advance(state);
}

static int expect_identifier(parser *state, char *out, size_t capacity) {
    if (state->current.kind != TOKEN_IDENTIFIER ||
        state->current.length == 0u ||
        state->current.length >= capacity)
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "expected bounded identifier");
    memcpy(out, state->current.start, state->current.length);
    out[state->current.length] = '\0';
    return advance(state);
}

static int expect_number(parser *state, uint64_t *out) {
    if (state->current.kind != TOKEN_NUMBER)
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "expected unsigned integer literal");
    *out = state->current.number;
    return advance(state);
}

static int expect_semicolon(parser *state) {
    return expect_punctuation(state, ";");
}

static int scalar_layout(const token *value, uint64_t *size,
                         uint32_t *alignment) {
    if (token_is(value, "u8") || token_is(value, "i8")) {
        *size = 1u; *alignment = 1u; return 1;
    }
    if (token_is(value, "u16") || token_is(value, "i16")) {
        *size = 2u; *alignment = 2u; return 1;
    }
    if (token_is(value, "u32") || token_is(value, "i32")) {
        *size = 4u; *alignment = 4u; return 1;
    }
    if (token_is(value, "u64") || token_is(value, "i64")) {
        *size = 8u; *alignment = 8u; return 1;
    }
    return 0;
}

static type_record *find_type(parser *state, const char *name) {
    uint32_t index;
    for (index = 0u; index < state->type_count; ++index) {
        if (strcmp(state->types[index].name, name) == 0)
            return &state->types[index];
    }
    return NULL;
}

static int parse_module(parser *state) {
    char name[KREMNIY_NAME_CAP];
    if (!expect_keyword(state, "module") ||
        !expect_identifier(state, name, sizeof(name)))
        return 0;
    while (accept_punctuation(state, ".")) {
        char part[KREMNIY_NAME_CAP];
        if (!expect_identifier(state, part, sizeof(part))) return 0;
    }
    return 1;
}

static int parse_target_property(parser *state, uint32_t *seen) {
    char ignored[KREMNIY_NAME_CAP];
    uint32_t bit;
    if (token_is(&state->current, "isa")) {
        bit = UINT32_C(1) << 0;
        if (!advance(state) || !expect_identifier(state, ignored, sizeof(ignored))) return 0;
        if (strcmp(ignored, "x86_64") != 0)
            return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                               "v1 supports only x86_64 ISA");
    } else if (token_is(&state->current, "abi")) {
        bit = UINT32_C(1) << 1;
        if (!advance(state) || !expect_identifier(state, ignored, sizeof(ignored))) return 0;
        if (strcmp(ignored, "sysv64") != 0)
            return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                               "v1 supports only SysV64 ABI");
    } else if (token_is(&state->current, "model")) {
        bit = UINT32_C(1) << 2;
        if (!advance(state) || !expect_identifier(state, ignored, sizeof(ignored))) return 0;
        if (strcmp(ignored, "LP64") != 0)
            return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                               "v1 supports only LP64 data model");
    } else if (token_is(&state->current, "endian")) {
        bit = UINT32_C(1) << 3;
        if (!advance(state) || !expect_identifier(state, ignored, sizeof(ignored))) return 0;
        if (strcmp(ignored, "little") != 0)
            return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                               "v1 supports little-endian targets only");
    } else if (token_is(&state->current, "mode")) {
        bit = UINT32_C(1) << 4;
        if (!advance(state) || !expect_identifier(state, ignored, sizeof(ignored))) return 0;
        if (strcmp(ignored, "freestanding") != 0)
            return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                               "v1 supports freestanding mode only");
    } else if (token_is(&state->current, "no_alloc")) {
        bit = UINT32_C(1) << 5;
        if (!advance(state) || !expect_semicolon(state)) return 0;
        if ((*seen & bit) != 0u)
            return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                               "duplicate target property");
        *seen |= bit;
        return 1;
    } else {
        return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                           "unknown target property");
    }
    if (!expect_semicolon(state)) return 0;
    if ((*seen & bit) != 0u)
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "duplicate target property");
    *seen |= bit;
    return 1;
}

static int parse_target(parser *state) {
    char target_name[KREMNIY_NAME_CAP];
    uint32_t seen = 0u;
    if (!expect_keyword(state, "target") ||
        !expect_identifier(state, target_name, sizeof(target_name)))
        return 0;
    if (strcmp(target_name, "x86_64") != 0)
        return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                           "v1 supports target x86_64 only");
    if (!expect_punctuation(state, "{")) return 0;
    while (state->current.kind != TOKEN_EOF &&
           !punctuation_is(&state->current, "}")) {
        if (!parse_target_property(state, &seen)) return 0;
    }
    if (!expect_punctuation(state, "}")) return 0;
    if (seen != UINT32_C(0x3f))
        return parser_fail(state, KREMNIY_UNSUPPORTED_TARGET,
                           "target must declare ISA, ABI, model, endian, mode and no_alloc");
    return 1;
}

static int add_u64(uint64_t left, uint64_t right, uint64_t *out) {
    if (right > UINT64_MAX - left) return 0;
    *out = left + right;
    return 1;
}

static int align_u64(uint64_t value, uint32_t alignment, uint64_t *out) {
    uint64_t mask;
    if (alignment == 0u || (alignment & (alignment - 1u)) != 0u) return 0;
    mask = (uint64_t)alignment - 1u;
    if (value > UINT64_MAX - mask) return 0;
    *out = (value + mask) & ~mask;
    return 1;
}

static int validate_type_record(parser *state, type_record *record) {
    pl_layout_error_v1 error;
    pl_layout_status status;
    pl_layout_error_init(&error);
    status = pl_layout_contract_validate(&record->layout, &error);
    if (status != PL_LAYOUT_OK) {
        state->report->layout_status = (uint32_t)status;
        state->report->field_index = error.field_index;
        return parser_fail(state, KREMNIY_LAYOUT_REJECTED, error.message);
    }
    return 1;
}

static int parse_aggregate(parser *state, type_record *record,
                           uint32_t kind) {
    uint32_t aggregate_alignment = 1u;
    uint32_t explicit_alignment = 0u;
    uint64_t maximum_end = 0u;
    uint64_t aggregate_size = 0u;
    int packed = 0;

    if (!advance(state)) return 0;
    if (accept_keyword(state, "packed")) {
        packed = 1;
    } else if (accept_keyword(state, "align")) {
        uint64_t requested;
        if (!expect_punctuation(state, "(") ||
            !expect_number(state, &requested) ||
            !expect_punctuation(state, ")"))
            return 0;
        if (requested > UINT32_MAX)
            return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                               "aggregate alignment exceeds uint32");
        explicit_alignment = (uint32_t)requested;
    }

    if (!expect_punctuation(state, "{")) return 0;
    while (state->current.kind != TOKEN_EOF &&
           !punctuation_is(&state->current, "}")) {
        pl_layout_field_v1 *field;
        char field_name[KREMNIY_NAME_CAP];
        uint64_t field_size;
        uint64_t offset;
        uint64_t end;
        uint32_t field_alignment;
        if (record->layout.field_count >= KREMNIY_MAX_FIELDS)
            return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                               "aggregate exceeds maximum field count");
        if (!expect_identifier(state, field_name, sizeof(field_name)) ||
            !expect_punctuation(state, ":"))
            return 0;
        if (!scalar_layout(&state->current, &field_size, &field_alignment))
            return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                               "field type is not a v1 scalar type");
        if (!advance(state) ||
            !expect_punctuation(state, "@") ||
            !expect_keyword(state, "offset") ||
            !expect_punctuation(state, "(") ||
            !expect_number(state, &offset) ||
            !expect_punctuation(state, ")"))
            return 0;

        field = &record->fields[record->layout.field_count];
        memset(field, 0, sizeof(*field));
        field->struct_size = (uint32_t)sizeof(*field);
        field->abi_version = PL_LAYOUT_ABI_VERSION;
        (void)snprintf(field->name, sizeof(field->name), "%s", field_name);
        field->offset = offset;
        field->size = field_size;
        field->alignment = field_alignment;

        if (accept_punctuation(state, "@")) {
            uint64_t bit_offset;
            uint64_t bit_width;
            if (!expect_keyword(state, "bits") ||
                !expect_punctuation(state, "(") ||
                !expect_number(state, &bit_offset) ||
                !expect_punctuation(state, ",") ||
                !expect_number(state, &bit_width) ||
                !expect_punctuation(state, ")"))
                return 0;
            if (bit_offset > UINT32_MAX || bit_width > UINT32_MAX)
                return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                                   "bitfield range exceeds uint32");
            field->flags = PL_LAYOUT_FIELD_BITFIELD;
            field->bit_offset = (uint32_t)bit_offset;
            field->bit_width = (uint32_t)bit_width;
            field->storage_bits = (uint32_t)(field_size * 8u);
        }
        if (!expect_semicolon(state)) return 0;
        if (!add_u64(offset, field_size, &end))
            return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                               "field end overflows uint64");
        if (end > maximum_end) maximum_end = end;
        if (field_alignment > aggregate_alignment)
            aggregate_alignment = field_alignment;
        ++record->layout.field_count;
    }
    if (!expect_punctuation(state, "}")) return 0;
    if (!expect_semicolon(state)) return 0;

    if (packed) {
        aggregate_alignment = 1u;
        record->layout.flags = PL_LAYOUT_TYPE_PACKED;
    } else if (explicit_alignment != 0u) {
        aggregate_alignment = explicit_alignment;
    }
    if (!align_u64(maximum_end, aggregate_alignment, &aggregate_size))
        return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                           "aggregate size or alignment overflows");
    record->layout.kind = kind;
    record->layout.alignment = aggregate_alignment;
    record->layout.size = aggregate_size;
    record->layout.fields = record->fields;
    return validate_type_record(state, record);
}

static int parse_array(parser *state, type_record *record) {
    uint64_t count;
    uint64_t element_size;
    uint32_t element_alignment;
    if (!expect_punctuation(state, "[") ||
        !expect_number(state, &count) ||
        !expect_punctuation(state, "]"))
        return 0;
    if (count == 0u)
        return parser_fail(state, KREMNIY_LAYOUT_REJECTED,
                           "array element count must be positive");
    if (!scalar_layout(&state->current, &element_size, &element_alignment))
        return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                           "array element must be a v1 scalar type");
    if (!advance(state) || !expect_semicolon(state)) return 0;
    if (element_size != 0u && count > UINT64_MAX / element_size)
        return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                           "array size multiplication overflows");
    record->layout.kind = PL_LAYOUT_ARRAY;
    record->layout.element_size = element_size;
    record->layout.element_count = count;
    record->layout.element_alignment = element_alignment;
    record->layout.alignment = element_alignment;
    record->layout.size = element_size * count;
    return validate_type_record(state, record);
}

static int parse_type(parser *state) {
    char name[KREMNIY_NAME_CAP];
    type_record *record;
    if (!expect_keyword(state, "type") ||
        !expect_identifier(state, name, sizeof(name)) ||
        !expect_punctuation(state, "="))
        return 0;
    if (state->type_count >= KREMNIY_MAX_TYPES)
        return parser_fail(state, KREMNIY_LIMIT_EXCEEDED,
                           "translation unit exceeds maximum type count");
    if (find_type(state, name) != NULL)
        return parser_fail(state, KREMNIY_DUPLICATE_NAME,
                           "duplicate type name");
    record = &state->types[state->type_count];
    memset(record, 0, sizeof(*record));
    (void)snprintf(record->name, sizeof(record->name), "%s", name);
    record->layout.struct_size = (uint32_t)sizeof(record->layout);
    record->layout.abi_version = PL_LAYOUT_ABI_VERSION;
    if (token_is(&state->current, "struct")) {
        if (!parse_aggregate(state, record, PL_LAYOUT_STRUCT)) return 0;
    } else if (token_is(&state->current, "union")) {
        if (!parse_aggregate(state, record, PL_LAYOUT_UNION)) return 0;
    } else if (punctuation_is(&state->current, "[")) {
        if (!parse_array(state, record)) return 0;
    } else {
        return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                           "v1 type declaration requires struct, union or array");
    }
    ++state->type_count;
    return 1;
}

static int parse_layout_operation(parser *state, uint64_t *out) {
    char type_name[KREMNIY_NAME_CAP];
    type_record *record;
    if (accept_keyword(state, "sizeof")) {
        if (!expect_punctuation(state, "(") ||
            !expect_identifier(state, type_name, sizeof(type_name)) ||
            !expect_punctuation(state, ")"))
            return 0;
        record = find_type(state, type_name);
        if (record == NULL)
            return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                               "sizeof references an unknown type");
        *out = record->layout.size;
        return 1;
    }
    if (accept_keyword(state, "alignof")) {
        if (!expect_punctuation(state, "(") ||
            !expect_identifier(state, type_name, sizeof(type_name)) ||
            !expect_punctuation(state, ")"))
            return 0;
        record = find_type(state, type_name);
        if (record == NULL)
            return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                               "alignof references an unknown type");
        *out = record->layout.alignment;
        return 1;
    }
    if (accept_keyword(state, "offsetof")) {
        char field_name[KREMNIY_NAME_CAP];
        uint32_t index;
        if (!expect_punctuation(state, "(") ||
            !expect_identifier(state, type_name, sizeof(type_name)) ||
            !expect_punctuation(state, ",") ||
            !expect_identifier(state, field_name, sizeof(field_name)) ||
            !expect_punctuation(state, ")"))
            return 0;
        record = find_type(state, type_name);
        if (record == NULL)
            return parser_fail(state, KREMNIY_UNKNOWN_TYPE,
                               "offsetof references an unknown type");
        for (index = 0u; index < record->layout.field_count; ++index) {
            if (strcmp(record->fields[index].name, field_name) == 0) {
                *out = record->fields[index].offset;
                return 1;
            }
        }
        return parser_fail(state, KREMNIY_UNKNOWN_FIELD,
                           "offsetof references an unknown field");
    }
    return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                       "expected sizeof, alignof or offsetof");
}

static int compare_values(uint64_t left, const token *operation,
                          uint64_t right, int *out) {
    if (punctuation_is(operation, "==")) *out = left == right;
    else if (punctuation_is(operation, "!=")) *out = left != right;
    else if (punctuation_is(operation, "<")) *out = left < right;
    else if (punctuation_is(operation, "<=")) *out = left <= right;
    else if (punctuation_is(operation, ">")) *out = left > right;
    else if (punctuation_is(operation, ">=")) *out = left >= right;
    else return 0;
    return 1;
}

static int parse_contract_expression(parser *state, int *out_result) {
    token operation;
    uint64_t actual;
    uint64_t expected;
    int result;
    if (!parse_layout_operation(state, &actual)) return 0;
    operation = state->current;
    if (operation.kind != TOKEN_PUNCTUATION ||
        !(punctuation_is(&operation, "==") ||
          punctuation_is(&operation, "!=") ||
          punctuation_is(&operation, "<") ||
          punctuation_is(&operation, "<=") ||
          punctuation_is(&operation, ">") ||
          punctuation_is(&operation, ">=")))
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "expected layout comparison operator");
    if (!advance(state) || !expect_number(state, &expected)) return 0;
    if (!compare_values(actual, &operation, expected, &result))
        return parser_fail(state, KREMNIY_SYNTAX_ERROR,
                           "unsupported layout comparison");
    *out_result = result;
    return 1;
}

static int parse_contract(parser *state) {
    char contract_name[KREMNIY_NAME_CAP];
    int expression_result;
    int parenthesized = 0;
    if (!expect_keyword(state, "contract") ||
        !expect_identifier(state, contract_name, sizeof(contract_name)) ||
        !expect_punctuation(state, ":"))
        return 0;
    if (accept_keyword(state, "static_assert")) {
        parenthesized = 1;
        if (!expect_punctuation(state, "(")) return 0;
    }
    if (!parse_contract_expression(state, &expression_result)) return 0;
    if (parenthesized && !expect_punctuation(state, ")")) return 0;
    if (!expect_semicolon(state)) return 0;
    if (!expression_result)
        return parser_fail(state, KREMNIY_STATIC_ASSERT_FAILED,
                           "layout contract expression evaluated to false");
    ++state->contract_count;
    return 1;
}

kremniy_status kremniy_validate_source(const char *source,
                                       size_t source_length,
                                       kremniy_report_v1 *report) {
    parser state;
    if (report == NULL) return KREMNIY_INVALID_ARGUMENT;
    memset(report, 0, sizeof(*report));
    report->struct_size = (uint32_t)sizeof(*report);
    report->field_index = UINT32_MAX;
    if (source == NULL)
        return KREMNIY_INVALID_ARGUMENT;
    if (source_length == 0u || source_length > KREMNIY_MAX_SOURCE_BYTES) {
        report->status = KREMNIY_LIMIT_EXCEEDED;
        (void)snprintf(report->message, sizeof(report->message),
                       "source must contain 1..65536 bytes");
        return KREMNIY_LIMIT_EXCEEDED;
    }

    memset(&state, 0, sizeof(state));
    state.source = source;
    state.length = source_length;
    state.line = 1u;
    state.column = 1u;
    state.report = report;
    state.status = KREMNIY_OK;
    if (!lex_next(&state)) return state.status;

    if (!parse_module(&state) || !parse_target(&state))
        return state.status;
    while (state.current.kind != TOKEN_EOF) {
        if (token_is(&state.current, "type")) {
            if (!parse_type(&state)) return state.status;
        } else if (token_is(&state.current, "contract")) {
            if (!parse_contract(&state)) return state.status;
        } else {
            (void)parser_fail(&state, KREMNIY_UNSUPPORTED_DECLARATION,
                              "v1 frontend supports type and contract declarations only");
            return state.status;
        }
    }
    report->status = KREMNIY_OK;
    report->type_count = state.type_count;
    report->contract_count = state.contract_count;
    (void)snprintf(report->message, sizeof(report->message), "%s", "valid");
    return KREMNIY_OK;
}

const char *kremniy_status_code(kremniy_status status) {
    static const char *const codes[] = {
        "KREMNIY-0000",
        "KREMNIY-0001",
        "KREMNIY-0002",
        "KREMNIY-0003",
        "KREMNIY-0004",
        "KREMNIY-0005",
        "KREMNIY-0006",
        "KREMNIY-0007",
        "KREMNIY-0008",
        "KREMNIY-0009",
        "KREMNIY-0010"
    };
    return (unsigned)status < (sizeof(codes) / sizeof(codes[0]))
        ? codes[(unsigned)status] : "KREMNIY-UNKNOWN";
}
