#include "fd_utils.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void scan_line(const char *line, LogStats *stats) {
    stats->total_lines++;
    if (strstr(line, "ERROR") != NULL) {
        stats->error_count++;
    }
    if (strstr(line, "WARN") != NULL) {
        stats->warn_count++;
    }
    if (strstr(line, "INFO") != NULL) {
        stats->info_count++;
    }
}

int write_all_fd(int fd, const char *buf, size_t len) {
    size_t written_total = 0;

    while (written_total < len) {
        ssize_t w = write(fd, buf + written_total, len - written_total);
        if (w < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("write");
            return -1;
        }
        written_total += (size_t)w;
    }

    return 0;
}

int analyze_log_fd(const char *input_path, LogStats *stats) {
    if (!input_path || !stats) {
        return -1;
    }

    memset(stats, 0, sizeof(*stats));

    int fd = open(input_path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    char chunk[FD_BUF_SIZE];
    char line_buf[FD_BUF_SIZE];
    size_t line_len = 0;

    while (1) {
        ssize_t r = read(fd, chunk, sizeof(chunk));
        if (r < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            close(fd);
            return -1;
        }
        if (r == 0) {
            break;
        }

        stats->total_bytes += (size_t)r;

        for (ssize_t i = 0; i < r; i++) {
            char ch = chunk[i];
            if (ch == '\n') {
                line_buf[line_len] = '\0';
                scan_line(line_buf, stats);
                line_len = 0;
            } else if (line_len < sizeof(line_buf) - 1) {
                line_buf[line_len++] = ch;
            }
        }
    }

    if (line_len > 0) {
        line_buf[line_len] = '\0';
        scan_line(line_buf, stats);
    }

    if (close(fd) < 0) {
        perror("close");
        return -1;
    }

    return 0;
}

int write_report_fd(const char *report_path, const char *source_path, const LogStats *stats) {
    if (!report_path || !source_path || !stats) {
        return -1;
    }

    int out_fd = open(report_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        perror("open (report)");
        return -1;
    }

    char report_buf[1024];
    int n = snprintf(
        report_buf,
        sizeof(report_buf),
        "=== LOG TAHLIL HISOBOTI (FD) ===\n"
        "Fayl: %s\n"
        "Jami baytlar: %zu\n"
        "Jami qatorlar: %zu\n"
        "ERROR soni: %zu\n"
        "WARN soni: %zu\n"
        "INFO soni: %zu\n",
        source_path,
        stats->total_bytes,
        stats->total_lines,
        stats->error_count,
        stats->warn_count,
        stats->info_count
    );

    if (n < 0 || (size_t)n >= sizeof(report_buf)) {
        fprintf(stderr, "Hisobot buferi sig'madi\n");
        close(out_fd);
        return -1;
    }

    if (write_all_fd(out_fd, report_buf, (size_t)n) < 0) {
        close(out_fd);
        return -1;
    }

    if (close(out_fd) < 0) {
        perror("close (report)");
        return -1;
    }

    return 0;
}
