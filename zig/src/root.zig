const std = @import("std");

export fn ivhs_pytyliki_zig_abi_version() callconv(.c) u32 {
    return 1;
}

/// Status: 0 success, 1 null output, 2 division by zero, 3 signed overflow.
export fn ivhs_pytyliki_checked_divide_i64(
    numerator: i64,
    denominator: i64,
    out: ?*i64,
) callconv(.c) u8 {
    const destination = out orelse return 1;
    if (denominator == 0) return 2;
    if (numerator == std.math.minInt(i64) and denominator == -1) return 3;
    destination.* = @divTrunc(numerator, denominator);
    return 0;
}

test "checked division preserves signed truncation" {
    var result: i64 = 0;
    try std.testing.expectEqual(@as(u8, 0), ivhs_pytyliki_checked_divide_i64(-17, 5, &result));
    try std.testing.expectEqual(@as(i64, -3), result);
}

test "checked division rejects zero and signed overflow" {
    var result: i64 = 99;
    try std.testing.expectEqual(@as(u8, 2), ivhs_pytyliki_checked_divide_i64(1, 0, &result));
    try std.testing.expectEqual(@as(u8, 3), ivhs_pytyliki_checked_divide_i64(std.math.minInt(i64), -1, &result));
    try std.testing.expectEqual(@as(u8, 1), ivhs_pytyliki_checked_divide_i64(1, 1, null));
}
