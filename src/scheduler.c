/*
 * scheduler.c
 * Input handling, display routines, and utility functions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"
#include "colors.h"

/* ==================================================================
 * Utility Functions
 * ================================================================== */

void copy_processes(Process dest[], const Process src[], int n)
{
    memcpy(dest, src, (size_t)n * sizeof(Process));
}

void sort_by_arrival(Process p[], int n)
{
    /* simple bubble sort – fine for n <= 100 */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrival_time > p[j + 1].arrival_time ||
                (p[j].arrival_time == p[j + 1].arrival_time &&
                 p[j].pid > p[j + 1].pid)) {
                Process tmp = p[j];
                p[j]     = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

void reset_process_state(Process p[], int n)
{
    for (int i = 0; i < n; i++) {
        p[i].remaining_time  = p[i].burst_time;
        p[i].waiting_time    = 0;
        p[i].turnaround_time = 0;
        p[i].response_time   = 0;
        p[i].completion_time = 0;
        p[i].started         = 0;
    }
}

/* ------------------------------------------------------------------
 * Helper: initialise a freshly-read process entry
 * ------------------------------------------------------------------ */
static void init_process(Process *pr)
{
    pr->remaining_time  = pr->burst_time;
    pr->waiting_time    = 0;
    pr->turnaround_time = 0;
    pr->response_time   = 0;
    pr->completion_time = 0;
    pr->started         = 0;
}

/* ==================================================================
 * Input – Terminal
 * ================================================================== */

int read_processes_terminal(Process p[])
{
    int n;
    printf("\n  Enter number of processes (1-%d): ", MAX_PROCESSES);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESSES) {
        printf("  " FG_BRED "✗" RST " Invalid number of processes.\n");
        int c; while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }

    printf("\n  For each process enter:  PID  ArrivalTime  BurstTime  Priority\n");
    printf("  (Priority is only used by Priority Scheduling; enter 0 otherwise)\n\n");

    for (int i = 0; i < n; i++) {
        printf("  Process %d: ", i + 1);
        if (scanf("%d %d %d %d",
                  &p[i].pid,
                  &p[i].arrival_time,
                  &p[i].burst_time,
                  &p[i].priority) != 4) {
            printf("  " FG_BRED "✗" RST " Invalid input format.\n");
            int c; while ((c = getchar()) != '\n' && c != EOF);
            return -1;
        }

        if (p[i].arrival_time < 0) {
            printf("  " FG_BRED "✗" RST " Arrival time must be >= 0.\n");
            return -1;
        }
        if (p[i].burst_time <= 0) {
            printf("  " FG_BRED "✗" RST " Burst time must be > 0.\n");
            return -1;
        }
        init_process(&p[i]);
    }
    return n;
}

/* ==================================================================
 * Input – File
 *
 * File format:
 *   <number_of_processes>
 *   <pid> <arrival_time> <burst_time> <priority>
 *   ...
 * ================================================================== */

int read_processes_file(Process p[], const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("  " FG_BRED "✗" RST " Cannot open file '%s'.\n", filename);
        return -1;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n < 1 || n > MAX_PROCESSES) {
        printf("  " FG_BRED "✗" RST " Invalid number of processes in file.\n");
        fclose(fp);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d %d %d %d",
                   &p[i].pid,
                   &p[i].arrival_time,
                   &p[i].burst_time,
                   &p[i].priority) != 4) {
            printf("  " FG_BRED "✗" RST " Invalid data at line %d of file.\n", i + 2);
            fclose(fp);
            return -1;
        }

        if (p[i].arrival_time < 0 || p[i].burst_time <= 0) {
            printf("  " FG_BRED "✗" RST " Invalid values for process %d.\n", p[i].pid);
            fclose(fp);
            return -1;
        }
        init_process(&p[i]);
    }

    fclose(fp);
    return n;
}

/* ==================================================================
 * Display – Process Table (Unicode + coloured)
 * ================================================================== */

void print_process_table(Process p[], int n)
{
    printf("\n");
    printf("  " FG_CYN "┌─────────┬─────────┬───────┬──────────┬──────────┬────────────┬──────────┐" RST "\n");

    printf("  " FG_CYN "│" RST BOLD " Process " RST
           FG_CYN "│" RST BOLD " Arrival " RST
           FG_CYN "│" RST BOLD " Burst " RST
           FG_CYN "│" RST BOLD " Priority " RST
           FG_CYN "│" RST BOLD " Waiting  " RST
           FG_CYN "│" RST BOLD " Turnaround " RST
           FG_CYN "│" RST BOLD " Response " RST
           FG_CYN "│" RST "\n");

    printf("  " FG_CYN "├─────────┼─────────┼───────┼──────────┼──────────┼────────────┼──────────┤" RST "\n");

    for (int i = 0; i < n; i++) {
        const char *pc = get_pid_color(p[i].pid);
        printf("  " FG_CYN "│" RST " %sP%-6d" RST
               " " FG_CYN "│" RST " %-7d"
               " " FG_CYN "│" RST " %-5d"
               " " FG_CYN "│" RST " %-8d"
               " " FG_CYN "│" RST " %-8d"
               " " FG_CYN "│" RST " %-10d"
               " " FG_CYN "│" RST " %-8d"
               " " FG_CYN "│" RST "\n",
               pc, p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].priority,
               p[i].waiting_time,
               p[i].turnaround_time,
               p[i].response_time);
    }

    printf("  " FG_CYN "└─────────┴─────────┴───────┴──────────┴──────────┴────────────┴──────────┘" RST "\n");
}

/* ==================================================================
 * Display – Gantt Chart (Unicode + coloured PIDs)
 *
 * Each cell is a fixed 6-column slot.
 * ================================================================== */

void print_gantt_chart(GanttChart *g)
{
    if (!g || g->count == 0) return;

    printf("\n  " BOLD FG_BWHT "Gantt Chart:" RST "\n\n");

    /* ---- top border ---- */
    printf("  " FG_CYN);
    for (int i = 0; i < g->count; i++)
        printf("%s──────", i == 0 ? "┌" : "┬");
    printf("┐" RST "\n");

    /* ---- process labels ---- */
    printf("  ");
    for (int i = 0; i < g->count; i++) {
        printf(FG_CYN "│" RST);
        if (g->entries[i].pid == -1)
            printf(" " DIM "IDLE" RST " ");
        else
            printf(" %sP%-4d" RST,
                   get_pid_color(g->entries[i].pid),
                   g->entries[i].pid);
    }
    printf(FG_CYN "│" RST "\n");

    /* ---- bottom border ---- */
    printf("  " FG_CYN);
    for (int i = 0; i < g->count; i++)
        printf("%s──────", i == 0 ? "└" : "┴");
    printf("┘" RST "\n");

    /* ---- time markers (aligned under corner chars) ---- */
    printf("  ");
    for (int i = 0; i < g->count; i++)
        printf("%-7d", g->entries[i].start_time);
    printf("%d\n", g->entries[g->count - 1].end_time);
}

/* ==================================================================
 * Export - SBench 6 ASCII
 *
 * SBench 6 can import column-based ASCII data. This export writes
 * tab-separated numeric columns only:
 *
 *   time  cpu_pid  P<id>_active ...
 *
 * Use 1 sample per simulated time unit. CPU idle is written as pid 0.
 * ================================================================== */

static int pid_at_time(const GanttChart *g, int time)
{
    for (int i = 0; i < g->count; i++) {
        if (time >= g->entries[i].start_time &&
            time <  g->entries[i].end_time) {
            return g->entries[i].pid;
        }
    }
    return -1;
}

int export_sbench6_ascii(const Process p[], int n,
                         const GanttChart *g,
                         const char *filename)
{
    if (!p || n <= 0 || !g || g->count <= 0 || !filename) {
        return 0;
    }

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        return 0;
    }

    int start = g->entries[0].start_time;
    int end   = g->entries[g->count - 1].end_time;

    for (int t = start; t < end; t++) {
        int pid = pid_at_time(g, t);

        fprintf(fp, "%d\t%d", t, (pid < 0) ? 0 : pid);
        for (int i = 0; i < n; i++) {
            fprintf(fp, "\t%d", (pid == p[i].pid) ? 1 : 0);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return 1;
}
