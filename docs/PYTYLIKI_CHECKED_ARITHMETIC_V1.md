# Pytyliki checked arithmetic v1

This increment implements a native C11 arithmetic contract for unsigned 64-bit
values. It is deliberately narrower than a complete language arithmetic model.

## API

Public header: `modules/checked/include/pytyliki/checked.h`.

| Policy | Operations | Result |
|---|---|---|
| Checked | add, subtract, multiply, divide | Status plus output written only on success |
| Wrapping | add, subtract, multiply | Unsigned modulo-`2^64` result |
| Saturating | add, subtract, multiply | Clamped to `[0, UINT64_MAX]` |

Checked division reports `PL_CHECKED_DIVIDE_BY_ZERO` for a zero divisor.
Checked add/subtract/multiply report `PL_CHECKED_OVERFLOW` when the mathematical
result is outside the `u64` range. A null output pointer reports
`PL_CHECKED_INVALID_ARGUMENT`. On every failure the output value is unchanged.

The implementation uses explicit comparisons before arithmetic. It does not rely
on compiler-specific overflow builtins or signed-overflow behavior.

## Traceability to the supplied plans

- **200-point low-level language plan, point 3:** native `u64` checked,
  wrapping and saturating operations are implemented and covered by C tests.
  The existing `checked.*_u64` source intrinsics remain parser/type/effect
  checked only; source execution and lowering are not present.
- **100-point language roadmap, point 5:** partial. This increment covers
  `u64` only. The complete fixed-width integer family, signed arithmetic,
  floating-point semantics and source-language lowering are not implemented.
- Trapping arithmetic is intentionally not exposed as an aborting C helper.
  It needs a language-level trap/panic ABI and deterministic diagnostic contract
  before it can be implemented safely as a source operation.

## Verification

The module has a standalone CMake target and a CTest named
`checked-arithmetic-u64-v1-tests`. Local verification for this increment used
GCC 14.2.0 with `-std=c11 -Wall -Wextra -Wpedantic -Werror`, followed by a
standalone CMake build and CTest run. The full Pytyliki root build and its
complete test suite were not run in this environment.

## Maturity boundary

This is a reusable native API, not a complete arithmetic implementation in
Pytyliki source. The next integration gate is a versioned runtime bridge from the
stable source intrinsic IDs to these functions, followed by differential tests
against the language semantics. Additional widths and signed arithmetic must be
added with independent overflow and boundary tests.
