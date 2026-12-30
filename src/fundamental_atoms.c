#include "fundamental_atoms.h"

#include <stddef.h>
#include <stdint.h>

static const char *const kAtomIds[PL_FA_ATOM_COUNT] = {
    "transistor",
    "logic_gate",
    "clock_tick",
    "signal_edge",
    "propagation_delay",
    "setup_hold_time",
    "metastability",
    "voltage_level",
    "leakage_current",
    "gate_capacitance",
    "pcb_trace",
    "via",
    "pin",
    "bus",
    "bus_arbitration",
    "die",
    "interposer",
    "through_silicon_via",
    "flip_flop",
    "latch",
    "sram_cell",
    "dram_capacitor",
    "row_column_address",
    "refresh_cycle",
    "bank_group",
    "memory_channel",
    "memory_rank",
    "ecc_bit",
    "parity_bit",
    "cache_line",
    "cache_tag_set_way",
    "mesi_state",
    "store_buffer_entry",
    "load_queue_entry",
    "reorder_buffer_entry",
    "reservation_station",
    "branch_predictor_entry",
    "tlb_entry",
    "page_table_entry",
    "model_specific_register",
    "control_status_register",
    "general_purpose_register",
    "vector_register",
    "flag_condition_code",
    "micro_operation",
    "efuse",
    "jtag_test_access_port",
    "scan_chain",
    "power_gate",
    "clock_gate",
    "pll_phase",
    "serdes_lane",
    "link_symbol",
    "scrambler_seed",
    "training_pattern",
    "eye_diagram_point",
    "impedance_match",
    "crosstalk_victim",
    "ground_bounce",
    "thermal_throttle_step",
    "sign_bit",
    "exponent_field",
    "mantissa_significand",
    "nan_payload",
    "denormal_subnormal",
    "infinity_representation",
    "twos_complement",
    "saturation_flag",
    "carry_borrow_propagate",
    "alignment_padding",
    "endianness_marker",
    "bitfield_mask",
    "shift_amount",
    "rotate_wrap",
    "population_count",
    "leading_zero_count",
    "trailing_zero_count",
    "bit_scan_forward_reverse",
    "byte_swap",
    "nibble",
    "machine_word_halfword_doubleword",
    "sentinel_value",
    "magic_number",
    "checksum_crc_residue",
    "hash_digest_word",
    "nonce",
    "salt",
    "initialization_vector",
    "key_schedule_round_key",
    "s_box_entry",
    "permutation_index",
    "entropy_bit",
    "timestamp_tick",
    "epoch_offset",
    "leap_second_indicator",
    "timezone_bias",
    "utf_8_continuation_byte",
    "utf_16_surrogate_pair",
    "null_terminator",
    "length_prefix",
    "token_kind",
    "source_location",
    "span_range",
    "interned_string_id",
    "symbol_index",
    "scope_depth",
    "de_bruijn_index",
    "type_tag",
    "vtable_slot",
    "itable_offset",
    "stack_frame_pointer",
    "return_address",
    "stack_slot",
    "register_class",
    "live_interval",
    "use_def_chain_link",
    "phi_node_operand",
    "basic_block_id",
    "dominance_frontier_node",
    "loop_nest_depth",
    "induction_variable_step",
    "memory_alias_set",
    "escape_analysis_bit",
    "inline_threshold_score",
    "debug_info_tag",
    "relocation_type",
    "section_attribute",
    "segment_selector",
    "descriptor_privilege_level",
    "interrupt_vector_index",
    "syscall_number",
    "file_descriptor",
    "inode_number",
    "block_number",
    "mutex_spin_count",
    "futex_word"
};

size_t pl_fa_atom_count(void)
{
    return PL_FA_ATOM_COUNT;
}

const char *pl_fa_atom_id(size_t index)
{
    return index < PL_FA_ATOM_COUNT ? kAtomIds[index] : NULL;
}

int pl_fa_atom_find(const char *atom_id)
{
    if (atom_id == NULL) return -1;
    for (size_t index = 0u; index < PL_FA_ATOM_COUNT; ++index) {
        if (strcmp(kAtomIds[index], atom_id) == 0) return (int)index;
    }
    return -1;
}

int pl_fa_mask_u64(unsigned offset, unsigned width, uint64_t *mask)
{
    if (mask == NULL || width == 0u || width > 64u || offset >= 64u ||
        width > 64u - offset) return -1;
    *mask = width == 64u ? UINT64_MAX :
            ((UINT64_C(1) << width) - UINT64_C(1)) << offset;
    return 0;
}

int pl_fa_extract_u64(uint64_t value, unsigned offset, unsigned width,
                      uint64_t *result)
{
    uint64_t mask = 0u;
    if (result == NULL || pl_fa_mask_u64(offset, width, &mask) != 0) return -1;
    *result = (value & mask) >> offset;
    return 0;
}

int pl_fa_rotate_left_u64(uint64_t value, unsigned amount, unsigned width,
                          uint64_t *result)
{
    uint64_t mask = 0u;
    if (result == NULL || pl_fa_mask_u64(0u, width, &mask) != 0) return -1;
    amount %= width;
    value &= mask;
    *result = amount == 0u ? value :
              ((value << amount) | (value >> (width - amount))) & mask;
    return 0;
}

unsigned pl_fa_popcount_u64(uint64_t value)
{
    unsigned count = 0u;
    while (value != 0u) {
        value &= value - UINT64_C(1);
        ++count;
    }
    return count;
}

unsigned pl_fa_clz_u64(uint64_t value)
{
    unsigned count = 0u;
    if (value == 0u) return 64u;
    for (uint64_t bit = UINT64_C(1) << 63u; (value & bit) == 0u; bit >>= 1u) ++count;
    return count;
}

unsigned pl_fa_ctz_u64(uint64_t value)
{
    unsigned count = 0u;
    if (value == 0u) return 64u;
    while ((value & UINT64_C(1)) == 0u) {
        value >>= 1u;
        ++count;
    }
    return count;
}

int pl_fa_bswap(uint64_t value, unsigned byte_count, uint64_t *result)
{
    uint64_t swapped = 0u;
    if (result == NULL || byte_count == 0u || byte_count > 8u) return -1;
    for (unsigned index = 0u; index < byte_count; ++index) {
        swapped = (swapped << 8u) | (value & UINT64_C(0xff));
        value >>= 8u;
    }
    *result = swapped;
    return 0;
}

int pl_fa_utf8_validate(const uint8_t *data, size_t length)
{
    size_t index = 0u;
    if (data == NULL && length != 0u) return -1;
    while (index < length) {
        const uint8_t first = data[index];
        size_t continuation = 0u;
        uint8_t second_min = 0x80u;
        uint8_t second_max = 0xbfu;
        if (first <= 0x7fu) {
            ++index;
            continue;
        } else if (first >= 0xc2u && first <= 0xdfu) {
            continuation = 1u;
        } else if (first >= 0xe0u && first <= 0xefu) {
            continuation = 2u;
            if (first == 0xe0u) second_min = 0xa0u;
            if (first == 0xedu) second_max = 0x9fu;
        } else if (first >= 0xf0u && first <= 0xf4u) {
            continuation = 3u;
            if (first == 0xf0u) second_min = 0x90u;
            if (first == 0xf4u) second_max = 0x8fu;
        } else {
            return 0;
        }
        if (continuation > length - index - 1u) return 0;
        if (data[index + 1u] < second_min || data[index + 1u] > second_max) return 0;
        for (size_t offset = 2u; offset <= continuation; ++offset) {
            if (data[index + offset] < 0x80u || data[index + offset] > 0xbfu) return 0;
        }
        index += continuation + 1u;
    }
    return 1;
}

int pl_fa_decode_vlq(const uint8_t *data, size_t length,
                     uint64_t *value, size_t *consumed)
{
    uint64_t decoded = 0u;
    if (data == NULL || value == NULL || consumed == NULL) return -1;
    for (size_t index = 0u; index < 10u; ++index) {
        uint64_t payload;
        if (index >= length) return -1;
        payload = (uint64_t)(data[index] & 0x7fu);
        if (decoded > (UINT64_MAX - payload) / UINT64_C(128)) return -1;
        decoded = decoded * UINT64_C(128) + payload;
        if ((data[index] & 0x80u) == 0u) {
            *value = decoded;
            *consumed = index + 1u;
            return 0;
        }
    }
    return -1;
}
