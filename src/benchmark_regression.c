#include "benchmark_regression.h"

#include <math.h>

static int valid_stats(const pl_benchmark_stats *stats) {
    return stats != NULL &&
        stats->sample_count > 0u &&
        isfinite(stats->median) && stats->median >= 0.0 &&
        isfinite(stats->median_absolute_deviation) &&
        stats->median_absolute_deviation >= 0.0;
}

int pl_benchmark_regression_assess(
    const pl_benchmark_stats *baseline,
    const pl_benchmark_stats *current,
    double minimum_change_percent,
    pl_benchmark_regression_report *out
) {
    pl_benchmark_regression_report report;
    double relative_change;
    double noise;
    double threshold;

    if (!valid_stats(baseline) || !valid_stats(current) || out == NULL ||
        !isfinite(minimum_change_percent) ||
        minimum_change_percent <= 0.0 || minimum_change_percent > 50.0) {
        return -1;
    }

    report.baseline_median = baseline->median;
    report.current_median = current->median;
    report.change_percent = 0.0;
    report.noise_floor_percent = 0.0;
    report.decision_threshold_percent = minimum_change_percent;
    report.change = PL_BENCHMARK_CHANGE_INCONCLUSIVE;

    /* A zero baseline has no meaningful relative latency denominator. */
    if (baseline->median == 0.0) {
        *out = report;
        return 0;
    }

    relative_change = (current->median - baseline->median) / baseline->median;
    noise = (fmax(
        baseline->median_absolute_deviation,
        current->median_absolute_deviation
    ) / baseline->median) * 148.26;
    threshold = fmax(minimum_change_percent, noise * 2.0);

    if (!isfinite(relative_change) || !isfinite(noise) || !isfinite(threshold)) {
        return -1;
    }

    report.change_percent = relative_change * 100.0;
    report.noise_floor_percent = noise;
    report.decision_threshold_percent = threshold;

    if (fabs(report.change_percent) <= threshold) {
        report.change = PL_BENCHMARK_CHANGE_STABLE;
    } else if (report.change_percent < 0.0) {
        report.change = PL_BENCHMARK_CHANGE_IMPROVED;
    } else {
        report.change = PL_BENCHMARK_CHANGE_REGRESSED;
    }

    if (!isfinite(report.change_percent)) return -1;
    *out = report;
    return 0;
}
