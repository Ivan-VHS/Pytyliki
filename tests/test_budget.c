#include "budget.h"
#include "json_output.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_json_output(void)
{
    pl_cpu_info cpu = {0};
    pl_benchmark benchmark = {0};
    pl_analysis analysis = {0};
    char buffer[2048];
    size_t length;
    FILE *stream = tmpfile();

    assert(stream != NULL);
    (void)snprintf(cpu.vendor, sizeof(cpu.vendor), "A\\"Vendor\\\\Test");
    (void)snprintf(cpu.model, sizeof(cpu.model), "Model\\nOne");
    cpu.logical_cpus = 8u;
    cpu.family = 6u;
    cpu.model_id = 158u;
    benchmark.iterations = UINT64_C(1000000);
    benchmark.elapsed_ms = 12.5;
    benchmark.score = 80.0;
    analysis.files_scanned = 3u;
    analysis.findings = 2u;
    analysis.read_errors = 1u;

    assert(pl_json_write_report(stream, &cpu, &benchmark, &analysis) == 1);
    assert(fflush(stream) == 0);
    assert(fseek(stream, 0L, SEEK_END) == 0);
    {
        const long size = ftell(stream);
        assert(size > 0L && (size_t)size < sizeof(buffer));
        length = (size_t)size;
    }
    assert(fseek(stream, 0L, SEEK_SET) == 0);
    assert(fread(buffer, 1u, length, stream) == length);
    buffer[length] = '\\0';

    assert(strstr(buffer, "\\"schema\\":\\"pytyliki.processor-report.v1\\"") != NULL);
    assert(strstr(buffer, "\\"vendor\\":\\"A\\\\\\"Vendor\\\\\\\\Test\\"") != NULL);
    assert(strstr(buffer, "\\"model\\":\\"Model\\\\nOne\\"") != NULL);
    assert(strstr(buffer, "\\"iterations\\":1000000") != NULL);
    assert(strstr(buffer, "\\"read_errors\\":1") != NULL);

    assert(fclose(stream) == 0);
}

int main(void) {
    pl_budget_plan plan;
    assert(pl_budget_init(&plan, 500) == 0);
    assert(plan.planned_uah == 500);
    assert(plan.remaining_uah == 0);
    assert(!plan.over_budget);
    assert(pl_budget_apply_scenario(&plan, "coffee") == 0);
    assert(plan.planned_uah == 500);
    assert(plan.allocations_uah[4] == 460);
    assert(plan.allocations_uah[5] == 40);
    assert(pl_budget_set_allocation(&plan, 4, 0) == 0);
    assert(pl_budget_set_allocation(&plan, 5, 0) == 0);
    assert(pl_budget_set_allocation(&plan, 0, 550) == 0);
    assert(plan.over_budget);
    assert(plan.remaining_uah == -50);
    assert(pl_budget_set_allocation(&plan, 0, -1) != 0);
    assert(pl_budget_set_allocation(&plan, PL_BUDGET_CATEGORY_COUNT, 1) != 0);
    assert(pl_budget_apply_scenario(&plan, "unknown") != 0);
    assert(pl_budget_init(&plan, PL_BUDGET_MAX_UAH + 1) != 0);
    test_json_output();
    puts("Pytyliki budget planner and JSON output tests: PASS");
    return 0;
}
