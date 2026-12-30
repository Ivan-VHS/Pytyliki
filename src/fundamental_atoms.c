#include "fundamental_atoms.h"

#include <stddef.h>
#include <stdint.h>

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
