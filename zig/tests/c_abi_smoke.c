#include "division.h"
#include "ivhs_pytyliki_zig.h"

int main(void) {
    int64_t quotient = 0;
    pl_division_result euclidean = {0, 0};

    if (ivhs_pytyliki_zig_abi_version() != 1u) return 1;
    if (ivhs_pytyliki_checked_divide_i64(-17, 5, &quotient) != 0u || quotient != -3) return 2;
    if (ivhs_pytyliki_checked_divide_i64(1, 0, &quotient) != 2u) return 3;
    if (pl_division_euclidean(-17, 5, &euclidean) != 0) return 4;
    if (euclidean.quotient != -4 || euclidean.remainder != 3) return 5;
    return 0;
}
