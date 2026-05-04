/*
 * metrics.c
 * Calculate and display scheduling performance metrics.
 */

#include <stdio.h>
#include "scheduler.h"
#include "colors.h"

/* ==================================================================
 * Calculate Metrics
 * ================================================================== */

Metrics calculate_metrics(Process p[], int n, GanttChart *g)
{
    Metrics m = {0};

    double sum_wait = 0, sum_tat = 0, sum_resp = 0;
    int    total_burst = 0;

    for (int i = 0; i < n; i++) {
        sum_wait  += p[i].waiting_time;
        sum_tat   += p[i].turnaround_time;
        sum_resp  += p[i].response_time;
        total_burst += p[i].burst_time;
    }

    m.avg_waiting_time    = sum_wait / n;
    m.avg_turnaround_time = sum_tat  / n;
    m.avg_response_time   = sum_resp / n;

    int total_time = g->entries[g->count - 1].end_time
                   - g->entries[0].start_time;

    m.cpu_utilization = (total_time > 0)
                            ? ((double)total_burst / total_time) * 100.0
                            : 0.0;

    m.throughput = (total_time > 0)
                       ? (double)n / total_time
                       : 0.0;

    return m;
}

/* ==================================================================
 * Print Metrics (coloured Unicode table)
 * ================================================================== */

void print_metrics(Metrics *m)
{
    printf("\n  " BOLD FG_BWHT "Performance Metrics:" RST "\n");

    printf("  " FG_CYN "┌──────────────────────────┬───────────┐" RST "\n");

    printf("  " FG_CYN "│" RST BOLD " %-24s " RST
           FG_CYN "│" RST BOLD " %-9s " RST
           FG_CYN "│" RST "\n", "Metric", "Value");

    printf("  " FG_CYN "├──────────────────────────┼───────────┤" RST "\n");

    printf("  " FG_CYN "│" RST " %-24s "
           FG_CYN "│" RST " " FG_BYEL "%-9.2f" RST " "
           FG_CYN "│" RST "\n", "Avg Waiting Time", m->avg_waiting_time);

    printf("  " FG_CYN "│" RST " %-24s "
           FG_CYN "│" RST " " FG_BYEL "%-9.2f" RST " "
           FG_CYN "│" RST "\n", "Avg Turnaround Time", m->avg_turnaround_time);

    printf("  " FG_CYN "│" RST " %-24s "
           FG_CYN "│" RST " " FG_BYEL "%-9.2f" RST " "
           FG_CYN "│" RST "\n", "Avg Response Time", m->avg_response_time);

    printf("  " FG_CYN "│" RST " %-24s "
           FG_CYN "│" RST " " FG_BGRN "%-8.2f%%" RST " "
           FG_CYN "│" RST "\n", "CPU Utilization", m->cpu_utilization);

    printf("  " FG_CYN "│" RST " %-24s "
           FG_CYN "│" RST " " FG_BYEL "%-9.4f" RST " "
           FG_CYN "│" RST "\n", "Throughput (proc/unit)", m->throughput);

    printf("  " FG_CYN "└──────────────────────────┴───────────┘" RST "\n");
}
