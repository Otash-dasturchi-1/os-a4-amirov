#ifndef FD_UTILS_H
#define FD_UTILS_H

#include <stddef.h>

#define FD_BUF_SIZE 4096

typedef struct {
    size_t total_bytes;
    size_t total_lines;
    size_t error_count;
    size_t warn_count;
    size_t info_count;
} LogStats;

int analyze_log_fd(const char *input_path, LogStats *stats);
int write_all_fd(int fd, const char *buf, size_t len);
int write_report_fd(const char *report_path, const char *source_path, const LogStats *stats);

#endif
