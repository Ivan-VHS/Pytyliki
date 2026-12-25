#include "pytyliki/system_tools.h"

#include <stdio.h>
#include <string.h>

static const pt_system_program g_programs[PT_SYSTEM_PROGRAM_COUNT] = {
    {"PYT-SYS-0001", "inspect_system_program_catalog", "Inspect system program catalog", "shell_terminal", "Inspects system program catalog evidence using bounded, read-only processing.", "implemented"},
    {"PYT-SYS-0002", "lookup_system_program_catalog", "Lookup system program catalog", "shell_terminal", "Resolves system program catalog evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0003", "verify_system_program_catalog", "Verify system program catalog", "shell_terminal", "Verifies system program catalog evidence using bounded, read-only processing.", "implemented"},
    {"PYT-SYS-0004", "inspect_system_program_descriptor", "Inspect system program descriptor", "shell_terminal", "Inspects system program descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0005", "lookup_system_program_descriptor", "Lookup system program descriptor", "shell_terminal", "Resolves system program descriptor evidence using bounded, read-only processing.", "implemented"},
    {"PYT-SYS-0006", "verify_system_program_descriptor", "Verify system program descriptor", "shell_terminal", "Verifies system program descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0007", "inspect_command_alias", "Inspect command alias", "shell_terminal", "Inspects command alias evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0008", "lookup_command_alias", "Lookup command alias", "shell_terminal", "Resolves command alias evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0009", "verify_command_alias", "Verify command alias", "shell_terminal", "Verifies command alias evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0010", "inspect_command_path", "Inspect command path", "shell_terminal", "Inspects command path evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0011", "lookup_command_path", "Lookup command path", "shell_terminal", "Resolves command path evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0012", "verify_command_path", "Verify command path", "shell_terminal", "Verifies command path evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0013", "inspect_command_history", "Inspect command history", "shell_terminal", "Inspects command history evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0014", "lookup_command_history", "Lookup command history", "shell_terminal", "Resolves command history evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0015", "verify_command_history", "Verify command history", "shell_terminal", "Verifies command history evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0016", "inspect_completion_index", "Inspect completion index", "shell_terminal", "Inspects completion index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0017", "lookup_completion_index", "Lookup completion index", "shell_terminal", "Resolves completion index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0018", "verify_completion_index", "Verify completion index", "shell_terminal", "Verifies completion index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0019", "inspect_argument_vector", "Inspect argument vector", "shell_terminal", "Inspects argument vector evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0020", "lookup_argument_vector", "Lookup argument vector", "shell_terminal", "Resolves argument vector evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0021", "verify_argument_vector", "Verify argument vector", "shell_terminal", "Verifies argument vector evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0022", "inspect_environment_names", "Inspect environment names", "shell_terminal", "Inspects environment names evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0023", "lookup_environment_names", "Lookup environment names", "shell_terminal", "Resolves environment names evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0024", "verify_environment_names", "Verify environment names", "shell_terminal", "Verifies environment names evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0025", "inspect_locale_profile", "Inspect locale profile", "shell_terminal", "Inspects locale profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0026", "lookup_locale_profile", "Lookup locale profile", "shell_terminal", "Resolves locale profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0027", "verify_locale_profile", "Verify locale profile", "shell_terminal", "Verifies locale profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0028", "inspect_terminal_geometry", "Inspect terminal geometry", "shell_terminal", "Inspects terminal geometry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0029", "lookup_terminal_geometry", "Lookup terminal geometry", "shell_terminal", "Resolves terminal geometry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0030", "verify_terminal_geometry", "Verify terminal geometry", "shell_terminal", "Verifies terminal geometry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0031", "inspect_terminal_device", "Inspect terminal device", "shell_terminal", "Inspects terminal device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0032", "lookup_terminal_device", "Lookup terminal device", "shell_terminal", "Resolves terminal device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0033", "verify_terminal_device", "Verify terminal device", "shell_terminal", "Verifies terminal device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0034", "inspect_job_table", "Inspect job table", "shell_terminal", "Inspects job table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0035", "lookup_job_table", "Lookup job table", "shell_terminal", "Resolves job table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0036", "verify_job_table", "Verify job table", "shell_terminal", "Verifies job table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0037", "calculate_file_crc32", "Calculate file CRC32", "filesystem_storage", "Calculates a CRC-32 checksum for a caller-selected file without modifying it.", "implemented"},
    {"PYT-SYS-0038", "verify_file_crc32", "Verify file crc32", "filesystem_storage", "Verifies file crc32 evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0039", "report_file_crc32", "Report file crc32", "filesystem_storage", "Reports file crc32 evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0040", "render_file_hex_dump", "Render file hex dump", "filesystem_storage", "Renders a bounded hexadecimal view of a caller-selected file.", "implemented"},
    {"PYT-SYS-0041", "verify_file_hex_dump", "Verify file hex dump", "filesystem_storage", "Verifies file hex dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0042", "report_file_hex_dump", "Report file hex dump", "filesystem_storage", "Reports file hex dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0043", "normalize_path", "Normalize path", "filesystem_storage", "Normalizes lexical path separators and dot components while rejecting parent traversal.", "implemented"},
    {"PYT-SYS-0044", "verify_path", "Verify path", "filesystem_storage", "Verifies path evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0045", "report_path", "Report path", "filesystem_storage", "Reports path evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0046", "inspect_directory_tree", "Inspect directory tree", "filesystem_storage", "Inspects directory tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0047", "verify_directory_tree", "Verify directory tree", "filesystem_storage", "Verifies directory tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0048", "report_directory_tree", "Report directory tree", "filesystem_storage", "Reports directory tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0049", "inspect_directory_size", "Inspect directory size", "filesystem_storage", "Inspects directory size evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0050", "verify_directory_size", "Verify directory size", "filesystem_storage", "Verifies directory size evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0051", "report_directory_size", "Report directory size", "filesystem_storage", "Reports directory size evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0052", "inspect_file_age", "Inspect file age", "filesystem_storage", "Inspects file age evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0053", "verify_file_age", "Verify file age", "filesystem_storage", "Verifies file age evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0054", "report_file_age", "Report file age", "filesystem_storage", "Reports file age evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0055", "inspect_file_type", "Inspect file type", "filesystem_storage", "Inspects file type evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0056", "verify_file_type", "Verify file type", "filesystem_storage", "Verifies file type evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0057", "report_file_type", "Report file type", "filesystem_storage", "Reports file type evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0058", "inspect_file_magic", "Inspect file magic", "filesystem_storage", "Inspects file magic evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0059", "verify_file_magic", "Verify file magic", "filesystem_storage", "Verifies file magic evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0060", "report_file_magic", "Report file magic", "filesystem_storage", "Reports file magic evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0061", "inspect_file_permissions", "Inspect file permissions", "filesystem_storage", "Inspects file permissions evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0062", "verify_file_permissions", "Verify file permissions", "filesystem_storage", "Verifies file permissions evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0063", "report_file_permissions", "Report file permissions", "filesystem_storage", "Reports file permissions evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0064", "inspect_file_owner", "Inspect file owner", "filesystem_storage", "Inspects file owner evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0065", "verify_file_owner", "Verify file owner", "filesystem_storage", "Verifies file owner evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0066", "report_file_owner", "Report file owner", "filesystem_storage", "Reports file owner evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0067", "inspect_file_links", "Inspect file links", "filesystem_storage", "Inspects file links evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0068", "verify_file_links", "Verify file links", "filesystem_storage", "Verifies file links evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0069", "report_file_links", "Report file links", "filesystem_storage", "Reports file links evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0070", "inspect_file_extents", "Inspect file extents", "filesystem_storage", "Inspects file extents evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0071", "verify_file_extents", "Verify file extents", "filesystem_storage", "Verifies file extents evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0072", "report_file_extents", "Report file extents", "filesystem_storage", "Reports file extents evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0073", "inspect_sparse_file", "Inspect sparse file", "filesystem_storage", "Inspects sparse file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0074", "verify_sparse_file", "Verify sparse file", "filesystem_storage", "Verifies sparse file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0075", "report_sparse_file", "Report sparse file", "filesystem_storage", "Reports sparse file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0076", "inspect_inode", "Inspect inode", "filesystem_storage", "Inspects inode evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0077", "verify_inode", "Verify inode", "filesystem_storage", "Verifies inode evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0078", "report_inode", "Report inode", "filesystem_storage", "Reports inode evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0079", "inspect_mount_table", "Inspect mount table", "filesystem_storage", "Inspects mount table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0080", "verify_mount_table", "Verify mount table", "filesystem_storage", "Verifies mount table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0081", "report_mount_table", "Report mount table", "filesystem_storage", "Reports mount table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0082", "inspect_volume_label", "Inspect volume label", "filesystem_storage", "Inspects volume label evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0083", "verify_volume_label", "Verify volume label", "filesystem_storage", "Verifies volume label evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0084", "report_volume_label", "Report volume label", "filesystem_storage", "Reports volume label evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0085", "inspect_filesystem_space", "Inspect filesystem space", "filesystem_storage", "Inspects filesystem space evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0086", "verify_filesystem_space", "Verify filesystem space", "filesystem_storage", "Verifies filesystem space evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0087", "report_filesystem_space", "Report filesystem space", "filesystem_storage", "Reports filesystem space evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0088", "inspect_filesystem_quota", "Inspect filesystem quota", "filesystem_storage", "Inspects filesystem quota evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0089", "verify_filesystem_quota", "Verify filesystem quota", "filesystem_storage", "Verifies filesystem quota evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0090", "report_filesystem_quota", "Report filesystem quota", "filesystem_storage", "Reports filesystem quota evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0091", "inspect_file_lock", "Inspect file lock", "filesystem_storage", "Inspects file lock evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0092", "verify_file_lock", "Verify file lock", "filesystem_storage", "Verifies file lock evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0093", "report_file_lock", "Report file lock", "filesystem_storage", "Reports file lock evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0094", "inspect_symlink", "Inspect symlink", "filesystem_storage", "Inspects symlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0095", "verify_symlink", "Verify symlink", "filesystem_storage", "Verifies symlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0096", "report_symlink", "Report symlink", "filesystem_storage", "Reports symlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0097", "inspect_hardlink", "Inspect hardlink", "filesystem_storage", "Inspects hardlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0098", "verify_hardlink", "Verify hardlink", "filesystem_storage", "Verifies hardlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0099", "report_hardlink", "Report hardlink", "filesystem_storage", "Reports hardlink evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0100", "inspect_archive_header", "Inspect archive header", "filesystem_storage", "Inspects archive header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0101", "verify_archive_header", "Verify archive header", "filesystem_storage", "Verifies archive header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0102", "report_archive_header", "Report archive header", "filesystem_storage", "Reports archive header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0103", "inspect_process_table", "Inspect process table", "process_scheduler", "Inspects process table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0104", "report_process_table", "Report process table", "process_scheduler", "Reports process table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0105", "compare_process_table", "Compare process table", "process_scheduler", "Compares process table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0106", "trace_process_table", "Trace process table", "process_scheduler", "Traces process table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0107", "inspect_process_identity", "Inspect process identity", "process_scheduler", "Inspects process identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0108", "report_process_identity", "Report process identity", "process_scheduler", "Reports process identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0109", "compare_process_identity", "Compare process identity", "process_scheduler", "Compares process identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0110", "trace_process_identity", "Trace process identity", "process_scheduler", "Traces process identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0111", "inspect_process_state", "Inspect process state", "process_scheduler", "Inspects process state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0112", "report_process_state", "Report process state", "process_scheduler", "Reports process state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0113", "compare_process_state", "Compare process state", "process_scheduler", "Compares process state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0114", "trace_process_state", "Trace process state", "process_scheduler", "Traces process state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0115", "inspect_process_tree", "Inspect process tree", "process_scheduler", "Inspects process tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0116", "report_process_tree", "Report process tree", "process_scheduler", "Reports process tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0117", "compare_process_tree", "Compare process tree", "process_scheduler", "Compares process tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0118", "trace_process_tree", "Trace process tree", "process_scheduler", "Traces process tree evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0119", "inspect_process_handles", "Inspect process handles", "process_scheduler", "Inspects process handles evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0120", "report_process_handles", "Report process handles", "process_scheduler", "Reports process handles evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0121", "compare_process_handles", "Compare process handles", "process_scheduler", "Compares process handles evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0122", "trace_process_handles", "Trace process handles", "process_scheduler", "Traces process handles evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0123", "inspect_process_threads", "Inspect process threads", "process_scheduler", "Inspects process threads evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0124", "report_process_threads", "Report process threads", "process_scheduler", "Reports process threads evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0125", "compare_process_threads", "Compare process threads", "process_scheduler", "Compares process threads evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0126", "trace_process_threads", "Trace process threads", "process_scheduler", "Traces process threads evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0127", "inspect_thread_affinity", "Inspect thread affinity", "process_scheduler", "Inspects thread affinity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0128", "report_thread_affinity", "Report thread affinity", "process_scheduler", "Reports thread affinity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0129", "compare_thread_affinity", "Compare thread affinity", "process_scheduler", "Compares thread affinity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0130", "trace_thread_affinity", "Trace thread affinity", "process_scheduler", "Traces thread affinity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0131", "inspect_scheduler_queue", "Inspect scheduler queue", "process_scheduler", "Inspects scheduler queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0132", "report_scheduler_queue", "Report scheduler queue", "process_scheduler", "Reports scheduler queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0133", "compare_scheduler_queue", "Compare scheduler queue", "process_scheduler", "Compares scheduler queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0134", "trace_scheduler_queue", "Trace scheduler queue", "process_scheduler", "Traces scheduler queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0135", "inspect_scheduler_class", "Inspect scheduler class", "process_scheduler", "Inspects scheduler class evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0136", "report_scheduler_class", "Report scheduler class", "process_scheduler", "Reports scheduler class evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0137", "compare_scheduler_class", "Compare scheduler class", "process_scheduler", "Compares scheduler class evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0138", "trace_scheduler_class", "Trace scheduler class", "process_scheduler", "Traces scheduler class evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0139", "inspect_priority_map", "Inspect priority map", "process_scheduler", "Inspects priority map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0140", "report_priority_map", "Report priority map", "process_scheduler", "Reports priority map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0141", "compare_priority_map", "Compare priority map", "process_scheduler", "Compares priority map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0142", "trace_priority_map", "Trace priority map", "process_scheduler", "Traces priority map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0143", "inspect_resource_limits", "Inspect resource limits", "process_scheduler", "Inspects resource limits evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0144", "report_resource_limits", "Report resource limits", "process_scheduler", "Reports resource limits evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0145", "compare_resource_limits", "Compare resource limits", "process_scheduler", "Compares resource limits evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0146", "trace_resource_limits", "Trace resource limits", "process_scheduler", "Traces resource limits evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0147", "inspect_open_descriptors", "Inspect open descriptors", "process_scheduler", "Inspects open descriptors evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0148", "report_open_descriptors", "Report open descriptors", "process_scheduler", "Reports open descriptors evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0149", "compare_open_descriptors", "Compare open descriptors", "process_scheduler", "Compares open descriptors evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0150", "trace_open_descriptors", "Trace open descriptors", "process_scheduler", "Traces open descriptors evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0151", "inspect_process_maps", "Inspect process maps", "process_scheduler", "Inspects process maps evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0152", "report_process_maps", "Report process maps", "process_scheduler", "Reports process maps evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0153", "compare_process_maps", "Compare process maps", "process_scheduler", "Compares process maps evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0154", "trace_process_maps", "Trace process maps", "process_scheduler", "Traces process maps evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0155", "inspect_memory_map", "Inspect memory map", "memory_virtual", "Inspects memory map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0156", "report_memory_map", "Report memory map", "memory_virtual", "Reports memory map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0157", "verify_memory_map", "Verify memory map", "memory_virtual", "Verifies memory map evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0158", "inspect_virtual_region", "Inspect virtual region", "memory_virtual", "Inspects virtual region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0159", "report_virtual_region", "Report virtual region", "memory_virtual", "Reports virtual region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0160", "verify_virtual_region", "Verify virtual region", "memory_virtual", "Verifies virtual region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0161", "inspect_physical_page", "Inspect physical page", "memory_virtual", "Inspects physical page evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0162", "report_physical_page", "Report physical page", "memory_virtual", "Reports physical page evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0163", "verify_physical_page", "Verify physical page", "memory_virtual", "Verifies physical page evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0164", "inspect_page_table", "Inspect page table", "memory_virtual", "Inspects page table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0165", "report_page_table", "Report page table", "memory_virtual", "Reports page table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0166", "verify_page_table", "Verify page table", "memory_virtual", "Verifies page table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0167", "inspect_heap_profile", "Inspect heap profile", "memory_virtual", "Inspects heap profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0168", "report_heap_profile", "Report heap profile", "memory_virtual", "Reports heap profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0169", "verify_heap_profile", "Verify heap profile", "memory_virtual", "Verifies heap profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0170", "inspect_stack_usage", "Inspect stack usage", "memory_virtual", "Inspects stack usage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0171", "report_stack_usage", "Report stack usage", "memory_virtual", "Reports stack usage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0172", "verify_stack_usage", "Verify stack usage", "memory_virtual", "Verifies stack usage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0173", "inspect_arena_state", "Inspect arena state", "memory_virtual", "Inspects arena state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0174", "report_arena_state", "Report arena state", "memory_virtual", "Reports arena state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0175", "verify_arena_state", "Verify arena state", "memory_virtual", "Verifies arena state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0176", "inspect_pool_state", "Inspect pool state", "memory_virtual", "Inspects pool state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0177", "report_pool_state", "Report pool state", "memory_virtual", "Reports pool state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0178", "verify_pool_state", "Verify pool state", "memory_virtual", "Verifies pool state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0179", "inspect_slab_cache", "Inspect slab cache", "memory_virtual", "Inspects slab cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0180", "report_slab_cache", "Report slab cache", "memory_virtual", "Reports slab cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0181", "verify_slab_cache", "Verify slab cache", "memory_virtual", "Verifies slab cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0182", "inspect_page_cache", "Inspect page cache", "memory_virtual", "Inspects page cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0183", "report_page_cache", "Report page cache", "memory_virtual", "Reports page cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0184", "verify_page_cache", "Verify page cache", "memory_virtual", "Verifies page cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0185", "inspect_swap_pressure", "Inspect swap pressure", "memory_virtual", "Inspects swap pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0186", "report_swap_pressure", "Report swap pressure", "memory_virtual", "Reports swap pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0187", "verify_swap_pressure", "Verify swap pressure", "memory_virtual", "Verifies swap pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0188", "inspect_memory_pressure", "Inspect memory pressure", "memory_virtual", "Inspects memory pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0189", "report_memory_pressure", "Report memory pressure", "memory_virtual", "Reports memory pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0190", "verify_memory_pressure", "Verify memory pressure", "memory_virtual", "Verifies memory pressure evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0191", "inspect_allocation_trace", "Inspect allocation trace", "memory_virtual", "Inspects allocation trace evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0192", "report_allocation_trace", "Report allocation trace", "memory_virtual", "Reports allocation trace evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0193", "verify_allocation_trace", "Verify allocation trace", "memory_virtual", "Verifies allocation trace evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0194", "inspect_mapped_file", "Inspect mapped file", "memory_virtual", "Inspects mapped file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0195", "report_mapped_file", "Report mapped file", "memory_virtual", "Reports mapped file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0196", "verify_mapped_file", "Verify mapped file", "memory_virtual", "Verifies mapped file evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0197", "inspect_cpu_identity", "Inspect cpu identity", "cpu_hardware", "Inspects cpu identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0198", "report_cpu_identity", "Report cpu identity", "cpu_hardware", "Reports cpu identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0199", "compare_cpu_identity", "Compare cpu identity", "cpu_hardware", "Compares cpu identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0200", "verify_cpu_identity", "Verify cpu identity", "cpu_hardware", "Verifies cpu identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0201", "inspect_cpu_topology", "Inspect cpu topology", "cpu_hardware", "Inspects cpu topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0202", "report_cpu_topology", "Report cpu topology", "cpu_hardware", "Reports cpu topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0203", "compare_cpu_topology", "Compare cpu topology", "cpu_hardware", "Compares cpu topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0204", "verify_cpu_topology", "Verify cpu topology", "cpu_hardware", "Verifies cpu topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0205", "inspect_cpu_feature", "Inspect cpu feature", "cpu_hardware", "Inspects cpu feature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0206", "report_cpu_feature", "Report cpu feature", "cpu_hardware", "Reports cpu feature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0207", "compare_cpu_feature", "Compare cpu feature", "cpu_hardware", "Compares cpu feature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0208", "verify_cpu_feature", "Verify cpu feature", "cpu_hardware", "Verifies cpu feature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0209", "inspect_cpu_cache", "Inspect cpu cache", "cpu_hardware", "Inspects cpu cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0210", "report_cpu_cache", "Report cpu cache", "cpu_hardware", "Reports cpu cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0211", "compare_cpu_cache", "Compare cpu cache", "cpu_hardware", "Compares cpu cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0212", "verify_cpu_cache", "Verify cpu cache", "cpu_hardware", "Verifies cpu cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0213", "inspect_cpu_frequency_evidence", "Inspect cpu frequency evidence", "cpu_hardware", "Inspects cpu frequency evidence evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0214", "report_cpu_frequency_evidence", "Report cpu frequency evidence", "cpu_hardware", "Reports cpu frequency evidence evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0215", "compare_cpu_frequency_evidence", "Compare cpu frequency evidence", "cpu_hardware", "Compares cpu frequency evidence evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0216", "verify_cpu_frequency_evidence", "Verify cpu frequency evidence", "cpu_hardware", "Verifies cpu frequency evidence evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0217", "inspect_numa_node", "Inspect numa node", "cpu_hardware", "Inspects numa node evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0218", "report_numa_node", "Report numa node", "cpu_hardware", "Reports numa node evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0219", "compare_numa_node", "Compare numa node", "cpu_hardware", "Compares numa node evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0220", "verify_numa_node", "Verify numa node", "cpu_hardware", "Verifies numa node evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0221", "inspect_isa_profile", "Inspect isa profile", "cpu_hardware", "Inspects isa profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0222", "report_isa_profile", "Report isa profile", "cpu_hardware", "Reports isa profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0223", "compare_isa_profile", "Compare isa profile", "cpu_hardware", "Compares isa profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0224", "verify_isa_profile", "Verify isa profile", "cpu_hardware", "Verifies isa profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0225", "inspect_vector_capability", "Inspect vector capability", "cpu_hardware", "Inspects vector capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0226", "report_vector_capability", "Report vector capability", "cpu_hardware", "Reports vector capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0227", "compare_vector_capability", "Compare vector capability", "cpu_hardware", "Compares vector capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0228", "verify_vector_capability", "Verify vector capability", "cpu_hardware", "Verifies vector capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0229", "inspect_timer_source", "Inspect timer source", "cpu_hardware", "Inspects timer source evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0230", "report_timer_source", "Report timer source", "cpu_hardware", "Reports timer source evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0231", "compare_timer_source", "Compare timer source", "cpu_hardware", "Compares timer source evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0232", "verify_timer_source", "Verify timer source", "cpu_hardware", "Verifies timer source evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0233", "inspect_clock_jitter", "Inspect clock jitter", "cpu_hardware", "Inspects clock jitter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0234", "report_clock_jitter", "Report clock jitter", "cpu_hardware", "Reports clock jitter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0235", "compare_clock_jitter", "Compare clock jitter", "cpu_hardware", "Compares clock jitter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0236", "verify_clock_jitter", "Verify clock jitter", "cpu_hardware", "Verifies clock jitter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0237", "inspect_hardware_counter", "Inspect hardware counter", "cpu_hardware", "Inspects hardware counter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0238", "report_hardware_counter", "Report hardware counter", "cpu_hardware", "Reports hardware counter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0239", "compare_hardware_counter", "Compare hardware counter", "cpu_hardware", "Compares hardware counter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0240", "verify_hardware_counter", "Verify hardware counter", "cpu_hardware", "Verifies hardware counter evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0241", "inspect_network_interface", "Inspect network interface", "network_sockets", "Inspects network interface evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0242", "report_network_interface", "Report network interface", "network_sockets", "Reports network interface evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0243", "compare_network_interface", "Compare network interface", "network_sockets", "Compares network interface evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0244", "validate_network_interface", "Validate network interface", "network_sockets", "Validates network interface evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0245", "trace_network_interface", "Trace network interface", "network_sockets", "Traces network interface evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0246", "inspect_interface_address", "Inspect interface address", "network_sockets", "Inspects interface address evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0247", "report_interface_address", "Report interface address", "network_sockets", "Reports interface address evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0248", "compare_interface_address", "Compare interface address", "network_sockets", "Compares interface address evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0249", "validate_interface_address", "Validate interface address", "network_sockets", "Validates interface address evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0250", "trace_interface_address", "Trace interface address", "network_sockets", "Traces interface address evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0251", "inspect_route_table", "Inspect route table", "network_sockets", "Inspects route table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0252", "report_route_table", "Report route table", "network_sockets", "Reports route table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0253", "compare_route_table", "Compare route table", "network_sockets", "Compares route table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0254", "validate_route_table", "Validate route table", "network_sockets", "Validates route table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0255", "trace_route_table", "Trace route table", "network_sockets", "Traces route table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0256", "inspect_neighbor_cache", "Inspect neighbor cache", "network_sockets", "Inspects neighbor cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0257", "report_neighbor_cache", "Report neighbor cache", "network_sockets", "Reports neighbor cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0258", "compare_neighbor_cache", "Compare neighbor cache", "network_sockets", "Compares neighbor cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0259", "validate_neighbor_cache", "Validate neighbor cache", "network_sockets", "Validates neighbor cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0260", "trace_neighbor_cache", "Trace neighbor cache", "network_sockets", "Traces neighbor cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0261", "inspect_socket_table", "Inspect socket table", "network_sockets", "Inspects socket table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0262", "report_socket_table", "Report socket table", "network_sockets", "Reports socket table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0263", "compare_socket_table", "Compare socket table", "network_sockets", "Compares socket table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0264", "validate_socket_table", "Validate socket table", "network_sockets", "Validates socket table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0265", "trace_socket_table", "Trace socket table", "network_sockets", "Traces socket table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0266", "inspect_socket_queue", "Inspect socket queue", "network_sockets", "Inspects socket queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0267", "report_socket_queue", "Report socket queue", "network_sockets", "Reports socket queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0268", "compare_socket_queue", "Compare socket queue", "network_sockets", "Compares socket queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0269", "validate_socket_queue", "Validate socket queue", "network_sockets", "Validates socket queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0270", "trace_socket_queue", "Trace socket queue", "network_sockets", "Traces socket queue evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0271", "inspect_tcp_state", "Inspect tcp state", "network_sockets", "Inspects tcp state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0272", "report_tcp_state", "Report tcp state", "network_sockets", "Reports tcp state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0273", "compare_tcp_state", "Compare tcp state", "network_sockets", "Compares tcp state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0274", "validate_tcp_state", "Validate tcp state", "network_sockets", "Validates tcp state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0275", "trace_tcp_state", "Trace tcp state", "network_sockets", "Traces tcp state evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0276", "inspect_udp_endpoint", "Inspect udp endpoint", "network_sockets", "Inspects udp endpoint evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0277", "report_udp_endpoint", "Report udp endpoint", "network_sockets", "Reports udp endpoint evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0278", "compare_udp_endpoint", "Compare udp endpoint", "network_sockets", "Compares udp endpoint evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0279", "validate_udp_endpoint", "Validate udp endpoint", "network_sockets", "Validates udp endpoint evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0280", "trace_udp_endpoint", "Trace udp endpoint", "network_sockets", "Traces udp endpoint evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0281", "inspect_dns_cache", "Inspect dns cache", "network_sockets", "Inspects dns cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0282", "report_dns_cache", "Report dns cache", "network_sockets", "Reports dns cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0283", "compare_dns_cache", "Compare dns cache", "network_sockets", "Compares dns cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0284", "validate_dns_cache", "Validate dns cache", "network_sockets", "Validates dns cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0285", "trace_dns_cache", "Trace dns cache", "network_sockets", "Traces dns cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0286", "inspect_resolver_config", "Inspect resolver config", "network_sockets", "Inspects resolver config evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0287", "report_resolver_config", "Report resolver config", "network_sockets", "Reports resolver config evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0288", "compare_resolver_config", "Compare resolver config", "network_sockets", "Compares resolver config evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0289", "validate_resolver_config", "Validate resolver config", "network_sockets", "Validates resolver config evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0290", "trace_resolver_config", "Trace resolver config", "network_sockets", "Traces resolver config evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0291", "inspect_firewall_rule", "Inspect firewall rule", "network_sockets", "Inspects firewall rule evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0292", "report_firewall_rule", "Report firewall rule", "network_sockets", "Reports firewall rule evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0293", "compare_firewall_rule", "Compare firewall rule", "network_sockets", "Compares firewall rule evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0294", "validate_firewall_rule", "Validate firewall rule", "network_sockets", "Validates firewall rule evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0295", "trace_firewall_rule", "Trace firewall rule", "network_sockets", "Traces firewall rule evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0296", "inspect_user_identity", "Inspect user identity", "security_access", "Inspects user identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0297", "report_user_identity", "Report user identity", "security_access", "Reports user identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0298", "verify_user_identity", "Verify user identity", "security_access", "Verifies user identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0299", "audit_user_identity", "Audit user identity", "security_access", "Audits user identity evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0300", "inspect_group_membership", "Inspect group membership", "security_access", "Inspects group membership evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0301", "report_group_membership", "Report group membership", "security_access", "Reports group membership evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0302", "verify_group_membership", "Verify group membership", "security_access", "Verifies group membership evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0303", "audit_group_membership", "Audit group membership", "security_access", "Audits group membership evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0304", "inspect_access_token", "Inspect access token", "security_access", "Inspects access token evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0305", "report_access_token", "Report access token", "security_access", "Reports access token evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0306", "verify_access_token", "Verify access token", "security_access", "Verifies access token evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0307", "audit_access_token", "Audit access token", "security_access", "Audits access token evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0308", "inspect_capability_set", "Inspect capability set", "security_access", "Inspects capability set evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0309", "report_capability_set", "Report capability set", "security_access", "Reports capability set evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0310", "verify_capability_set", "Verify capability set", "security_access", "Verifies capability set evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0311", "audit_capability_set", "Audit capability set", "security_access", "Audits capability set evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0312", "inspect_file_acl", "Inspect file acl", "security_access", "Inspects file acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0313", "report_file_acl", "Report file acl", "security_access", "Reports file acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0314", "verify_file_acl", "Verify file acl", "security_access", "Verifies file acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0315", "audit_file_acl", "Audit file acl", "security_access", "Audits file acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0316", "inspect_directory_acl", "Inspect directory acl", "security_access", "Inspects directory acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0317", "report_directory_acl", "Report directory acl", "security_access", "Reports directory acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0318", "verify_directory_acl", "Verify directory acl", "security_access", "Verifies directory acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0319", "audit_directory_acl", "Audit directory acl", "security_access", "Audits directory acl evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0320", "inspect_permission_mask", "Inspect permission mask", "security_access", "Inspects permission mask evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0321", "report_permission_mask", "Report permission mask", "security_access", "Reports permission mask evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0322", "verify_permission_mask", "Verify permission mask", "security_access", "Verifies permission mask evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0323", "audit_permission_mask", "Audit permission mask", "security_access", "Audits permission mask evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0324", "inspect_security_policy", "Inspect security policy", "security_access", "Inspects security policy evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0325", "report_security_policy", "Report security policy", "security_access", "Reports security policy evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0326", "verify_security_policy", "Verify security policy", "security_access", "Verifies security policy evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0327", "audit_security_policy", "Audit security policy", "security_access", "Audits security policy evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0328", "inspect_audit_record", "Inspect audit record", "security_access", "Inspects audit record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0329", "report_audit_record", "Report audit record", "security_access", "Reports audit record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0330", "verify_audit_record", "Verify audit record", "security_access", "Verifies audit record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0331", "audit_audit_record", "Audit audit record", "security_access", "Audits audit record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0332", "inspect_sandbox_profile", "Inspect sandbox profile", "security_access", "Inspects sandbox profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0333", "report_sandbox_profile", "Report sandbox profile", "security_access", "Reports sandbox profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0334", "verify_sandbox_profile", "Verify sandbox profile", "security_access", "Verifies sandbox profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0335", "audit_sandbox_profile", "Audit sandbox profile", "security_access", "Audits sandbox profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0336", "inspect_seccomp_profile", "Inspect seccomp profile", "security_access", "Inspects seccomp profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0337", "report_seccomp_profile", "Report seccomp profile", "security_access", "Reports seccomp profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0338", "verify_seccomp_profile", "Verify seccomp profile", "security_access", "Verifies seccomp profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0339", "audit_seccomp_profile", "Audit seccomp profile", "security_access", "Audits seccomp profile evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0340", "inspect_credential_cache", "Inspect credential cache", "security_access", "Inspects credential cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0341", "report_credential_cache", "Report credential cache", "security_access", "Reports credential cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0342", "verify_credential_cache", "Verify credential cache", "security_access", "Verifies credential cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0343", "audit_credential_cache", "Audit credential cache", "security_access", "Audits credential cache evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0344", "inspect_trust_store", "Inspect trust store", "security_access", "Inspects trust store evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0345", "report_trust_store", "Report trust store", "security_access", "Reports trust store evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0346", "verify_trust_store", "Verify trust store", "security_access", "Verifies trust store evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0347", "audit_trust_store", "Audit trust store", "security_access", "Audits trust store evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0348", "inspect_pci_inventory", "Inspect pci inventory", "device_driver_evidence", "Inspects pci inventory evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0349", "report_pci_inventory", "Report pci inventory", "device_driver_evidence", "Reports pci inventory evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0350", "verify_pci_inventory", "Verify pci inventory", "device_driver_evidence", "Verifies pci inventory evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0351", "compare_pci_inventory", "Compare pci inventory", "device_driver_evidence", "Compares pci inventory evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0352", "inspect_usb_topology", "Inspect usb topology", "device_driver_evidence", "Inspects usb topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0353", "report_usb_topology", "Report usb topology", "device_driver_evidence", "Reports usb topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0354", "verify_usb_topology", "Verify usb topology", "device_driver_evidence", "Verifies usb topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0355", "compare_usb_topology", "Compare usb topology", "device_driver_evidence", "Compares usb topology evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0356", "inspect_device_descriptor", "Inspect device descriptor", "device_driver_evidence", "Inspects device descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0357", "report_device_descriptor", "Report device descriptor", "device_driver_evidence", "Reports device descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0358", "verify_device_descriptor", "Verify device descriptor", "device_driver_evidence", "Verifies device descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0359", "compare_device_descriptor", "Compare device descriptor", "device_driver_evidence", "Compares device descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0360", "inspect_driver_manifest", "Inspect driver manifest", "device_driver_evidence", "Inspects driver manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0361", "report_driver_manifest", "Report driver manifest", "device_driver_evidence", "Reports driver manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0362", "verify_driver_manifest", "Verify driver manifest", "device_driver_evidence", "Verifies driver manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0363", "compare_driver_manifest", "Compare driver manifest", "device_driver_evidence", "Compares driver manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0364", "inspect_driver_signature", "Inspect driver signature", "device_driver_evidence", "Inspects driver signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0365", "report_driver_signature", "Report driver signature", "device_driver_evidence", "Reports driver signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0366", "verify_driver_signature", "Verify driver signature", "device_driver_evidence", "Verifies driver signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0367", "compare_driver_signature", "Compare driver signature", "device_driver_evidence", "Compares driver signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0368", "inspect_device_capability", "Inspect device capability", "device_driver_evidence", "Inspects device capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0369", "report_device_capability", "Report device capability", "device_driver_evidence", "Reports device capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0370", "verify_device_capability", "Verify device capability", "device_driver_evidence", "Verifies device capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0371", "compare_device_capability", "Compare device capability", "device_driver_evidence", "Compares device capability evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0372", "inspect_irq_assignment", "Inspect irq assignment", "device_driver_evidence", "Inspects irq assignment evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0373", "report_irq_assignment", "Report irq assignment", "device_driver_evidence", "Reports irq assignment evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0374", "verify_irq_assignment", "Verify irq assignment", "device_driver_evidence", "Verifies irq assignment evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0375", "compare_irq_assignment", "Compare irq assignment", "device_driver_evidence", "Compares irq assignment evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0376", "inspect_dma_descriptor", "Inspect dma descriptor", "device_driver_evidence", "Inspects dma descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0377", "report_dma_descriptor", "Report dma descriptor", "device_driver_evidence", "Reports dma descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0378", "verify_dma_descriptor", "Verify dma descriptor", "device_driver_evidence", "Verifies dma descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0379", "compare_dma_descriptor", "Compare dma descriptor", "device_driver_evidence", "Compares dma descriptor evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0380", "inspect_mmio_region", "Inspect mmio region", "device_driver_evidence", "Inspects mmio region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0381", "report_mmio_region", "Report mmio region", "device_driver_evidence", "Reports mmio region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0382", "verify_mmio_region", "Verify mmio region", "device_driver_evidence", "Verifies mmio region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0383", "compare_mmio_region", "Compare mmio region", "device_driver_evidence", "Compares mmio region evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0384", "inspect_firmware_metadata", "Inspect firmware metadata", "device_driver_evidence", "Inspects firmware metadata evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0385", "report_firmware_metadata", "Report firmware metadata", "device_driver_evidence", "Reports firmware metadata evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0386", "verify_firmware_metadata", "Verify firmware metadata", "device_driver_evidence", "Verifies firmware metadata evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0387", "compare_firmware_metadata", "Compare firmware metadata", "device_driver_evidence", "Compares firmware metadata evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0388", "inspect_block_device", "Inspect block device", "device_driver_evidence", "Inspects block device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0389", "report_block_device", "Report block device", "device_driver_evidence", "Reports block device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0390", "verify_block_device", "Verify block device", "device_driver_evidence", "Verifies block device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0391", "compare_block_device", "Compare block device", "device_driver_evidence", "Compares block device evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0392", "inspect_service_status", "Inspect service status", "service_boot", "Inspects service status evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0393", "report_service_status", "Report service status", "service_boot", "Reports service status evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0394", "verify_service_status", "Verify service status", "service_boot", "Verifies service status evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0395", "plan_service_status", "Plan service status", "service_boot", "Plans service status evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0396", "inspect_service_manifest", "Inspect service manifest", "service_boot", "Inspects service manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0397", "report_service_manifest", "Report service manifest", "service_boot", "Reports service manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0398", "verify_service_manifest", "Verify service manifest", "service_boot", "Verifies service manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0399", "plan_service_manifest", "Plan service manifest", "service_boot", "Plans service manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0400", "inspect_service_dependency", "Inspect service dependency", "service_boot", "Inspects service dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0401", "report_service_dependency", "Report service dependency", "service_boot", "Reports service dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0402", "verify_service_dependency", "Verify service dependency", "service_boot", "Verifies service dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0403", "plan_service_dependency", "Plan service dependency", "service_boot", "Plans service dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0404", "inspect_service_socket", "Inspect service socket", "service_boot", "Inspects service socket evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0405", "report_service_socket", "Report service socket", "service_boot", "Reports service socket evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0406", "verify_service_socket", "Verify service socket", "service_boot", "Verifies service socket evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0407", "plan_service_socket", "Plan service socket", "service_boot", "Plans service socket evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0408", "inspect_service_restart_plan", "Inspect service restart plan", "service_boot", "Inspects service restart plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0409", "report_service_restart_plan", "Report service restart plan", "service_boot", "Reports service restart plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0410", "verify_service_restart_plan", "Verify service restart plan", "service_boot", "Verifies service restart plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0411", "plan_service_restart_plan", "Plan service restart plan", "service_boot", "Plans service restart plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0412", "inspect_boot_argument", "Inspect boot argument", "service_boot", "Inspects boot argument evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0413", "report_boot_argument", "Report boot argument", "service_boot", "Reports boot argument evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0414", "verify_boot_argument", "Verify boot argument", "service_boot", "Verifies boot argument evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0415", "plan_boot_argument", "Plan boot argument", "service_boot", "Plans boot argument evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0416", "inspect_boot_stage", "Inspect boot stage", "service_boot", "Inspects boot stage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0417", "report_boot_stage", "Report boot stage", "service_boot", "Reports boot stage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0418", "verify_boot_stage", "Verify boot stage", "service_boot", "Verifies boot stage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0419", "plan_boot_stage", "Plan boot stage", "service_boot", "Plans boot stage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0420", "inspect_initramfs_entry", "Inspect initramfs entry", "service_boot", "Inspects initramfs entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0421", "report_initramfs_entry", "Report initramfs entry", "service_boot", "Reports initramfs entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0422", "verify_initramfs_entry", "Verify initramfs entry", "service_boot", "Verifies initramfs entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0423", "plan_initramfs_entry", "Plan initramfs entry", "service_boot", "Plans initramfs entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0424", "inspect_startup_entry", "Inspect startup entry", "service_boot", "Inspects startup entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0425", "report_startup_entry", "Report startup entry", "service_boot", "Reports startup entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0426", "verify_startup_entry", "Verify startup entry", "service_boot", "Verifies startup entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0427", "plan_startup_entry", "Plan startup entry", "service_boot", "Plans startup entry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0428", "inspect_shutdown_order", "Inspect shutdown order", "service_boot", "Inspects shutdown order evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0429", "report_shutdown_order", "Report shutdown order", "service_boot", "Reports shutdown order evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0430", "verify_shutdown_order", "Verify shutdown order", "service_boot", "Verifies shutdown order evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0431", "plan_shutdown_order", "Plan shutdown order", "service_boot", "Plans shutdown order evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0432", "inspect_package_manifest", "Inspect package manifest", "packages_deployment", "Inspects package manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0433", "verify_package_manifest", "Verify package manifest", "packages_deployment", "Verifies package manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0434", "compare_package_manifest", "Compare package manifest", "packages_deployment", "Compares package manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0435", "plan_package_manifest", "Plan package manifest", "packages_deployment", "Plans package manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0436", "inspect_package_signature", "Inspect package signature", "packages_deployment", "Inspects package signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0437", "verify_package_signature", "Verify package signature", "packages_deployment", "Verifies package signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0438", "compare_package_signature", "Compare package signature", "packages_deployment", "Compares package signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0439", "plan_package_signature", "Plan package signature", "packages_deployment", "Plans package signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0440", "inspect_package_hash", "Inspect package hash", "packages_deployment", "Inspects package hash evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0441", "verify_package_hash", "Verify package hash", "packages_deployment", "Verifies package hash evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0442", "compare_package_hash", "Compare package hash", "packages_deployment", "Compares package hash evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0443", "plan_package_hash", "Plan package hash", "packages_deployment", "Plans package hash evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0444", "inspect_package_dependency", "Inspect package dependency", "packages_deployment", "Inspects package dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0445", "verify_package_dependency", "Verify package dependency", "packages_deployment", "Verifies package dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0446", "compare_package_dependency", "Compare package dependency", "packages_deployment", "Compares package dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0447", "plan_package_dependency", "Plan package dependency", "packages_deployment", "Plans package dependency evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0448", "inspect_package_file_list", "Inspect package file list", "packages_deployment", "Inspects package file list evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0449", "verify_package_file_list", "Verify package file list", "packages_deployment", "Verifies package file list evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0450", "compare_package_file_list", "Compare package file list", "packages_deployment", "Compares package file list evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0451", "plan_package_file_list", "Plan package file list", "packages_deployment", "Plans package file list evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0452", "inspect_package_conflict", "Inspect package conflict", "packages_deployment", "Inspects package conflict evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0453", "verify_package_conflict", "Verify package conflict", "packages_deployment", "Verifies package conflict evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0454", "compare_package_conflict", "Compare package conflict", "packages_deployment", "Compares package conflict evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0455", "plan_package_conflict", "Plan package conflict", "packages_deployment", "Plans package conflict evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0456", "inspect_package_rollback", "Inspect package rollback", "packages_deployment", "Inspects package rollback evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0457", "verify_package_rollback", "Verify package rollback", "packages_deployment", "Verifies package rollback evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0458", "compare_package_rollback", "Compare package rollback", "packages_deployment", "Compares package rollback evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0459", "plan_package_rollback", "Plan package rollback", "packages_deployment", "Plans package rollback evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0460", "inspect_release_channel", "Inspect release channel", "packages_deployment", "Inspects release channel evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0461", "verify_release_channel", "Verify release channel", "packages_deployment", "Verifies release channel evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0462", "compare_release_channel", "Compare release channel", "packages_deployment", "Compares release channel evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0463", "plan_release_channel", "Plan release channel", "packages_deployment", "Plans release channel evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0464", "inspect_update_manifest", "Inspect update manifest", "packages_deployment", "Inspects update manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0465", "verify_update_manifest", "Verify update manifest", "packages_deployment", "Verifies update manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0466", "compare_update_manifest", "Compare update manifest", "packages_deployment", "Compares update manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0467", "plan_update_manifest", "Plan update manifest", "packages_deployment", "Plans update manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0468", "inspect_deployment_plan", "Inspect deployment plan", "packages_deployment", "Inspects deployment plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0469", "verify_deployment_plan", "Verify deployment plan", "packages_deployment", "Verifies deployment plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0470", "compare_deployment_plan", "Compare deployment plan", "packages_deployment", "Compares deployment plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0471", "plan_deployment_plan", "Plan deployment plan", "packages_deployment", "Plans deployment plan evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0472", "inspect_system_log", "Inspect system log", "logs_diagnostics", "Inspects system log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0473", "filter_system_log", "Filter system log", "logs_diagnostics", "Filters system log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0474", "verify_system_log", "Verify system log", "logs_diagnostics", "Verifies system log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0475", "report_system_log", "Report system log", "logs_diagnostics", "Reports system log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0476", "inspect_kernel_log", "Inspect kernel log", "logs_diagnostics", "Inspects kernel log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0477", "filter_kernel_log", "Filter kernel log", "logs_diagnostics", "Filters kernel log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0478", "verify_kernel_log", "Verify kernel log", "logs_diagnostics", "Verifies kernel log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0479", "report_kernel_log", "Report kernel log", "logs_diagnostics", "Reports kernel log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0480", "inspect_service_log", "Inspect service log", "logs_diagnostics", "Inspects service log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0481", "filter_service_log", "Filter service log", "logs_diagnostics", "Filters service log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0482", "verify_service_log", "Verify service log", "logs_diagnostics", "Verifies service log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0483", "report_service_log", "Report service log", "logs_diagnostics", "Reports service log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0484", "inspect_boot_log", "Inspect boot log", "logs_diagnostics", "Inspects boot log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0485", "filter_boot_log", "Filter boot log", "logs_diagnostics", "Filters boot log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0486", "verify_boot_log", "Verify boot log", "logs_diagnostics", "Verifies boot log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0487", "report_boot_log", "Report boot log", "logs_diagnostics", "Reports boot log evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0488", "inspect_crash_record", "Inspect crash record", "logs_diagnostics", "Inspects crash record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0489", "filter_crash_record", "Filter crash record", "logs_diagnostics", "Filters crash record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0490", "verify_crash_record", "Verify crash record", "logs_diagnostics", "Verifies crash record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0491", "report_crash_record", "Report crash record", "logs_diagnostics", "Reports crash record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0492", "inspect_core_dump", "Inspect core dump", "logs_diagnostics", "Inspects core dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0493", "filter_core_dump", "Filter core dump", "logs_diagnostics", "Filters core dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0494", "verify_core_dump", "Verify core dump", "logs_diagnostics", "Verifies core dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0495", "report_core_dump", "Report core dump", "logs_diagnostics", "Reports core dump evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0496", "inspect_event_stream", "Inspect event stream", "logs_diagnostics", "Inspects event stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0497", "filter_event_stream", "Filter event stream", "logs_diagnostics", "Filters event stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0498", "verify_event_stream", "Verify event stream", "logs_diagnostics", "Verifies event stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0499", "report_event_stream", "Report event stream", "logs_diagnostics", "Reports event stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0500", "inspect_diagnostic_bundle", "Inspect diagnostic bundle", "logs_diagnostics", "Inspects diagnostic bundle evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0501", "filter_diagnostic_bundle", "Filter diagnostic bundle", "logs_diagnostics", "Filters diagnostic bundle evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0502", "verify_diagnostic_bundle", "Verify diagnostic bundle", "logs_diagnostics", "Verifies diagnostic bundle evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0503", "report_diagnostic_bundle", "Report diagnostic bundle", "logs_diagnostics", "Reports diagnostic bundle evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0504", "inspect_health_snapshot", "Inspect health snapshot", "logs_diagnostics", "Inspects health snapshot evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0505", "filter_health_snapshot", "Filter health snapshot", "logs_diagnostics", "Filters health snapshot evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0506", "verify_health_snapshot", "Verify health snapshot", "logs_diagnostics", "Verifies health snapshot evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0507", "report_health_snapshot", "Report health snapshot", "logs_diagnostics", "Reports health snapshot evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0508", "inspect_error_registry", "Inspect error registry", "logs_diagnostics", "Inspects error registry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0509", "filter_error_registry", "Filter error registry", "logs_diagnostics", "Filters error registry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0510", "verify_error_registry", "Verify error registry", "logs_diagnostics", "Verifies error registry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0511", "report_error_registry", "Report error registry", "logs_diagnostics", "Reports error registry evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0512", "measure_text_stream", "Measure text stream", "developer_recovery", "Measures text stream evidence using bounded, read-only processing.", "implemented"},
    {"PYT-SYS-0513", "validate_text_stream", "Validate text stream", "developer_recovery", "Validates text stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0514", "inspect_text_stream", "Inspect text stream", "developer_recovery", "Inspects text stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0515", "verify_text_stream", "Verify text stream", "developer_recovery", "Verifies text stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0516", "measure_utf8_stream", "Measure utf8 stream", "developer_recovery", "Measures utf8 stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0517", "validate_utf8_stream", "Validate utf8 stream", "developer_recovery", "Validates utf8 stream evidence using bounded, read-only processing.", "implemented"},
    {"PYT-SYS-0518", "inspect_utf8_stream", "Inspect utf8 stream", "developer_recovery", "Inspects utf8 stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0519", "verify_utf8_stream", "Verify utf8 stream", "developer_recovery", "Verifies utf8 stream evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0520", "measure_elf_header", "Measure elf header", "developer_recovery", "Measures elf header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0521", "validate_elf_header", "Validate elf header", "developer_recovery", "Validates elf header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0522", "inspect_elf_header", "Inspect elf header", "developer_recovery", "Inspects elf header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0523", "verify_elf_header", "Verify elf header", "developer_recovery", "Verifies elf header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0524", "measure_elf_section", "Measure elf section", "developer_recovery", "Measures elf section evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0525", "validate_elf_section", "Validate elf section", "developer_recovery", "Validates elf section evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0526", "inspect_elf_section", "Inspect elf section", "developer_recovery", "Inspects elf section evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0527", "verify_elf_section", "Verify elf section", "developer_recovery", "Verifies elf section evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0528", "measure_pe_header", "Measure pe header", "developer_recovery", "Measures pe header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0529", "validate_pe_header", "Validate pe header", "developer_recovery", "Validates pe header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0530", "inspect_pe_header", "Inspect pe header", "developer_recovery", "Inspects pe header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0531", "verify_pe_header", "Verify pe header", "developer_recovery", "Verifies pe header evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0532", "measure_archive_index", "Measure archive index", "developer_recovery", "Measures archive index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0533", "validate_archive_index", "Validate archive index", "developer_recovery", "Validates archive index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0534", "inspect_archive_index", "Inspect archive index", "developer_recovery", "Inspects archive index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0535", "verify_archive_index", "Verify archive index", "developer_recovery", "Verifies archive index evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0536", "measure_binary_signature", "Measure binary signature", "developer_recovery", "Measures binary signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0537", "validate_binary_signature", "Validate binary signature", "developer_recovery", "Validates binary signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0538", "inspect_binary_signature", "Inspect binary signature", "developer_recovery", "Inspects binary signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0539", "verify_binary_signature", "Verify binary signature", "developer_recovery", "Verifies binary signature evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0540", "measure_checksum_manifest", "Measure checksum manifest", "developer_recovery", "Measures checksum manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0541", "validate_checksum_manifest", "Validate checksum manifest", "developer_recovery", "Validates checksum manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0542", "inspect_checksum_manifest", "Inspect checksum manifest", "developer_recovery", "Inspects checksum manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0543", "verify_checksum_manifest", "Verify checksum manifest", "developer_recovery", "Verifies checksum manifest evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0544", "measure_diff_patch", "Measure diff patch", "developer_recovery", "Measures diff patch evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0545", "validate_diff_patch", "Validate diff patch", "developer_recovery", "Validates diff patch evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0546", "inspect_diff_patch", "Inspect diff patch", "developer_recovery", "Inspects diff patch evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0547", "verify_diff_patch", "Verify diff patch", "developer_recovery", "Verifies diff patch evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0548", "measure_symbol_table", "Measure symbol table", "developer_recovery", "Measures symbol table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0549", "validate_symbol_table", "Validate symbol table", "developer_recovery", "Validates symbol table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0550", "inspect_symbol_table", "Inspect symbol table", "developer_recovery", "Inspects symbol table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0551", "verify_symbol_table", "Verify symbol table", "developer_recovery", "Verifies symbol table evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0552", "measure_debug_record", "Measure debug record", "developer_recovery", "Measures debug record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0553", "validate_debug_record", "Validate debug record", "developer_recovery", "Validates debug record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0554", "inspect_debug_record", "Inspect debug record", "developer_recovery", "Inspects debug record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0555", "verify_debug_record", "Verify debug record", "developer_recovery", "Verifies debug record evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0556", "measure_crash_triage", "Measure crash triage", "developer_recovery", "Measures crash triage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0557", "validate_crash_triage", "Validate crash triage", "developer_recovery", "Validates crash triage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0558", "inspect_crash_triage", "Inspect crash triage", "developer_recovery", "Inspects crash triage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0559", "verify_crash_triage", "Verify crash triage", "developer_recovery", "Verifies crash triage evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0560", "measure_recovery_point", "Measure recovery point", "developer_recovery", "Measures recovery point evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0561", "validate_recovery_point", "Validate recovery point", "developer_recovery", "Validates recovery point evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0562", "inspect_recovery_point", "Inspect recovery point", "developer_recovery", "Inspects recovery point evidence using bounded, read-only processing.", "specified"},
    {"PYT-SYS-0563", "verify_recovery_point", "Verify recovery point", "developer_recovery", "Verifies recovery point evidence using bounded, read-only processing.", "specified"},
};

size_t pt_system_program_count(void) { return PT_SYSTEM_PROGRAM_COUNT; }

const pt_system_program *pt_system_program_at(size_t index)
{
    return index < PT_SYSTEM_PROGRAM_COUNT ? &g_programs[index] : NULL;
}

const pt_system_program *pt_system_program_find(const char *slug)
{
    size_t index;
    if (slug == NULL || slug[0] == '\0') return NULL;
    for (index = 0u; index < PT_SYSTEM_PROGRAM_COUNT; ++index) {
        if (strcmp(g_programs[index].slug, slug) == 0) return &g_programs[index];
    }
    return NULL;
}

int pt_system_program_catalog_validate(void)
{
    size_t left;
    size_t right;
    char expected_id[16];
    if (PT_SYSTEM_PROGRAM_COUNT != 563u) return 0;
    for (left = 0u; left < PT_SYSTEM_PROGRAM_COUNT; ++left) {
        (void)snprintf(expected_id, sizeof(expected_id), "PYT-SYS-%04u", (unsigned)(left + 1u));
        if (g_programs[left].id == NULL || g_programs[left].slug == NULL ||
            g_programs[left].name == NULL || g_programs[left].domain == NULL ||
            g_programs[left].summary == NULL || g_programs[left].maturity_status == NULL) return 0;
        if (strcmp(g_programs[left].id, expected_id) != 0) return 0;
        for (right = left + 1u; right < PT_SYSTEM_PROGRAM_COUNT; ++right) {
            if (strcmp(g_programs[left].slug, g_programs[right].slug) == 0) return 0;
        }
    }
    return 1;
}

uint32_t pt_system_crc32(const void *data, size_t length)
{
    const uint8_t *bytes = (const uint8_t *)data;
    uint32_t crc = UINT32_C(0xffffffff);
    size_t index;
    unsigned bit;
    if (data == NULL && length != 0u) return 0u;
    for (index = 0u; index < length; ++index) {
        crc ^= bytes[index];
        for (bit = 0u; bit < 8u; ++bit) {
            const uint32_t mask = (uint32_t)-(int32_t)(crc & 1u);
            crc = (crc >> 1u) ^ (UINT32_C(0xedb88320) & mask);
        }
    }
    return ~crc;
}

static int pt_is_space(uint8_t value)
{
    return value == (uint8_t)' ' || value == (uint8_t)'\t' ||
           value == (uint8_t)'\r' || value == (uint8_t)'\n' ||
           value == (uint8_t)'\v' || value == (uint8_t)'\f';
}

int pt_system_text_measure(const uint8_t *data, size_t length, pt_text_stats *stats)
{
    size_t index;
    size_t column = 0u;
    int in_word = 0;
    if (stats == NULL || (data == NULL && length != 0u)) return 0;
    memset(stats, 0, sizeof(*stats));
    stats->bytes = length;
    for (index = 0u; index < length; ++index) {
        if (data[index] == (uint8_t)'\n') {
            ++stats->lines;
            if (column > stats->longest_line) stats->longest_line = column;
            column = 0u;
        } else {
            ++column;
        }
        if (pt_is_space(data[index])) in_word = 0;
        else if (!in_word) { ++stats->words; in_word = 1; }
    }
    if (column > 0u) {
        ++stats->lines;
        if (column > stats->longest_line) stats->longest_line = column;
    }
    return 1;
}

int pt_system_utf8_validate(const uint8_t *data, size_t length, size_t *error_offset)
{
    size_t index = 0u;
    if (error_offset != NULL) *error_offset = 0u;
    if (data == NULL && length != 0u) return 0;
    while (index < length) {
        const uint8_t first = data[index];
        size_t needed;
        uint32_t codepoint;
        if (first <= 0x7fu) { ++index; continue; }
        if (first >= 0xc2u && first <= 0xdfu) { needed = 1u; codepoint = (uint32_t)(first & 0x1fu); }
        else if (first >= 0xe0u && first <= 0xefu) { needed = 2u; codepoint = (uint32_t)(first & 0x0fu); }
        else if (first >= 0xf0u && first <= 0xf4u) { needed = 3u; codepoint = (uint32_t)(first & 0x07u); }
        else { if (error_offset != NULL) *error_offset = index; return 0; }
        if (needed > length - index - 1u) { if (error_offset != NULL) *error_offset = index; return 0; }
        if (needed >= 1u) {
            const uint8_t second = data[index + 1u];
            if ((second & 0xc0u) != 0x80u ||
                (first == 0xe0u && second < 0xa0u) ||
                (first == 0xedu && second >= 0xa0u) ||
                (first == 0xf0u && second < 0x90u) ||
                (first == 0xf4u && second > 0x8fu)) {
                if (error_offset != NULL) *error_offset = index + 1u;
                return 0;
            }
            codepoint = (codepoint << 6u) | (uint32_t)(second & 0x3fu);
        }
        if (needed >= 2u) {
            const uint8_t third = data[index + 2u];
            if ((third & 0xc0u) != 0x80u) {
                if (error_offset != NULL) *error_offset = index + 2u;
                return 0;
            }
            codepoint = (codepoint << 6u) | (uint32_t)(third & 0x3fu);
        }
        if (needed >= 3u) {
            const uint8_t fourth = data[index + 3u];
            if ((fourth & 0xc0u) != 0x80u) {
                if (error_offset != NULL) *error_offset = index + 3u;
                return 0;
            }
            codepoint = (codepoint << 6u) | (uint32_t)(fourth & 0x3fu);
        }
        if (codepoint > 0x10ffffu || (codepoint >= 0xd800u && codepoint <= 0xdfffu)) {
            if (error_offset != NULL) *error_offset = index;
            return 0;
        }
        index += needed + 1u;
    }
    return 1;
}

int pt_system_path_normalize(const char *input, char *output, size_t capacity)
{
    size_t in = 0u;
    size_t out = 0u;
    size_t length;
    int absolute;
    int drive_prefix = 0;
    if (input == NULL || output == NULL || capacity == 0u) return 0;
    output[0] = '\0';
    length = strlen(input);
    if (length == 0u || length >= PT_SYSTEM_TOOL_MAX_INPUT) return 0;
    absolute = input[0] == '/' || input[0] == '\\';
    if (length >= 2u && ((input[0] >= 'A' && input[0] <= 'Z') || (input[0] >= 'a' && input[0] <= 'z')) && input[1] == ':') {
        if (capacity < 3u) return 0;
        output[out++] = input[0]; output[out++] = ':'; output[out] = '\0';
        in = 2u; drive_prefix = 1; absolute = in < length && (input[in] == '/' || input[in] == '\\');
    }
    if (absolute) {
        if (out + 1u >= capacity) return 0;
        output[out++] = '/'; output[out] = '\0';
    }
    while (in < length) {
        size_t start;
        size_t component_length;
        while (in < length && (input[in] == '/' || input[in] == '\\')) ++in;
        if (in >= length) break;
        start = in;
        while (in < length && input[in] != '/' && input[in] != '\\') ++in;
        component_length = in - start;
        if (component_length == 1u && input[start] == '.') continue;
        if (component_length == 2u && input[start] == '.' && input[start + 1u] == '.') { output[0] = '\0'; return 0; }
        if (component_length == 0u) continue;
        if (out > 0u && output[out - 1u] != '/') {
            if (out + 1u >= capacity) { output[0] = '\0'; return 0; }
            output[out++] = '/';
        }
        if (component_length >= capacity - out) { output[0] = '\0'; return 0; }
        memcpy(output + out, input + start, component_length);
        out += component_length; output[out] = '\0';
    }
    if (out == 0u && drive_prefix == 0) {
        if (capacity < 2u) return 0;
        output[0] = '.'; output[1] = '\0';
    }
    if (out > 1u && output[out - 1u] == '/') output[out - 1u] = '\0';
    return 1;
}

int pt_system_hex_dump(const uint8_t *data, size_t length, char *output, size_t capacity)
{
    size_t offset;
    size_t used = 0u;
    if (output == NULL || capacity == 0u || (data == NULL && length != 0u) || length > PT_SYSTEM_TOOL_MAX_HEX_BYTES) return 0;
    output[0] = '\0';
    for (offset = 0u; offset < length; offset += 16u) {
        char line[96];
        size_t pos = 0u;
        size_t index;
        int written = snprintf(line, sizeof(line), "%08zx  ", offset);
        if (written < 0 || (size_t)written >= sizeof(line)) return 0;
        pos = (size_t)written;
        for (index = 0u; index < 16u; ++index) {
            if (offset + index < length) written = snprintf(line + pos, sizeof(line) - pos, "%02x ", data[offset + index]);
            else written = snprintf(line + pos, sizeof(line) - pos, "   ");
            if (written < 0 || (size_t)written >= sizeof(line) - pos) return 0;
            pos += (size_t)written;
        }
        if (pos + 2u >= sizeof(line)) return 0;
        line[pos++] = '\n'; line[pos] = '\0';
        if (pos >= capacity - used) { output[0] = '\0'; return 0; }
        memcpy(output + used, line, pos + 1u); used += pos;
    }
    return 1;
}
