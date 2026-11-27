#include "fd_utils.h"

#include <stdio.h>

static void print_usage(const char *prog) {
    printf("Ishlatilishi:\n");
    printf("  %s <log_fayl> [hisobot_fayl]\n", prog);
    printf("Masalan:\n");
    printf("  %s sample.log report.txt\n", prog);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        print_usage(argv[0]);
        return 1;
    }

    const char *input_path = argv[1];
    const char *report_path = (argc == 3) ? argv[2] : "fd_report.txt";

    LogStats stats;
    if (analyze_log_fd(input_path, &stats) < 0) {
        return 1;
    }

    printf("Fayl: %s\n", input_path);
    printf("Jami baytlar: %zu\n", stats.total_bytes);
    printf("Jami qatorlar: %zu\n", stats.total_lines);
    printf("ERROR: %zu | WARN: %zu | INFO: %zu\n",
           stats.error_count, stats.warn_count, stats.info_count);

    if (write_report_fd(report_path, input_path, &stats) < 0) {
        return 1;
    }

    printf("Hisobot yozildi: %s\n", report_path);
    return 0;
}
