#include "ivh/function_access.h"

const fa_item fa_project_items[] = {
    {"cpu-profile", "CPU and memory capability scan", "Processor", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "src/processor.c + Win32 GUI", "Read-only scan; does not tune hardware or firmware."},
    {"cpu-suite-pro-78", "CPU Suite Pro · 78 descriptors", "Processor", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "src/cpu_suite.c and processor catalogue", "78 catalogue descriptors do not imply 78 live hardware providers."},
    {"processor-studio-20", "Processor Studio · 20 domains", "Compute", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "processor_studio.h / pytyliki-studio", "The GUI must expose actual API rights and bounded transaction results."},
    {"neuro-suite", "Neuro Suite", "Compute", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "neuro_suite.h", "Registry/contract and local model checks are distinct from deployed inference providers."},
    {"metric-lab", "Metric Lab", "Analysis", FA_STATUS_C_NATIVE, FA_ROUTE_GUI, "src/metric_geometry.c + Win32 GUI", "Inputs must be normalized and comparison outputs remain advisory."},
    {"embedded-mcu", "Embedded MCU profile catalogue", "Embedded", FA_STATUS_C_NATIVE, FA_ROUTE_GUI, "src/embedded.c + Win32 GUI", "Profiles are advisory; flashing and target-specific hardware mutation are not provided."},
    {"json-reports", "Diagnostic JSON reports", "Diagnostics", FA_STATUS_C_NATIVE, FA_ROUTE_GUI, "src/json_output.c and report modules", "Reports are bounded local artifacts; no remote upload is implied."},
    {"source-review", "Source review", "Diagnostics", FA_STATUS_C_NATIVE, FA_ROUTE_GUI, "src/analysis modules + Win32 GUI", "Findings are review prompts rather than a security verdict."},
    {"processor-benchmark", "Bounded native processor benchmark", "Processor", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "src/processor.c · pl_processor_benchmark_suite", "Uses a fixed bounded workload; output is comparative evidence, not certification."},
    {"legacy-audio", "Legacy DSP test-vector controls", "Compatibility", FA_STATUS_PARTIAL, FA_ROUTE_GUI, "src/audio_dsp.c and win_gui.c", "Creative audio production belongs to VentuSample; retain only test-vector conformance needed by Pytyliki."}
};

const size_t fa_project_item_count = sizeof(fa_project_items) / sizeof(fa_project_items[0]);
