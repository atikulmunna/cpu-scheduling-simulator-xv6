/*
 * main.c
 * Entry point for the CPU Scheduling Simulator.
 * Provides a coloured, menu-driven CLI for loading processes,
 * running algorithms, and comparing results.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"
#include "colors.h"

/* ---- comparison helpers ---- */
#define NUM_ALGOS 6

typedef struct {
    char name[32];
    char short_name[16];
    Metrics m;
} AlgoResult;

static const char *algo_colors[NUM_ALGOS] = {
    FG_BCYN, FG_BYEL, FG_BGRN, FG_BMAG, FG_BRED, FG_BBLU
};

/* ==================================================================
 * Small helpers
 * ================================================================== */

static void flush_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void print_banner(void)
{
    printf("\n");
    printf("  " FG_CYN "╔══════════════════════════════════════════════╗" RST "\n");
    printf("  " FG_CYN "║" RST "                                              " FG_CYN "║" RST "\n");
    printf("  " FG_CYN "║" RST BOLD FG_BWHT "       CPU  SCHEDULING  SIMULATOR          " RST FG_CYN "║" RST "\n");
    printf("  " FG_CYN "║" RST DIM  "       Operating Systems Course Project    " RST FG_CYN "║" RST "\n");
    printf("  " FG_CYN "║" RST "                                              " FG_CYN "║" RST "\n");
    printf("  " FG_CYN "╚══════════════════════════════════════════════╝" RST "\n");
}

static void print_section(const char *name)
{
    printf("\n");
    printf("  " FG_CYN "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RST "\n");
    printf("    " BOLD FG_BWHT "%s" RST "\n", name);
    printf("  " FG_CYN "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" RST "\n");
}

static void show_results(Process working[], int n, GanttChart *gantt)
{
    print_gantt_chart(gantt);
    print_process_table(working, n);
    Metrics m = calculate_metrics(working, n, gantt);
    print_metrics(&m);
}

static int build_gantt_for_choice(int choice, Process original[], Process working[],
                                  int n, int quantum, GanttChart *gantt,
                                  char algorithm_name[], size_t name_size)
{
    copy_processes(working, original, n);
    reset_process_state(working, n);

    switch (choice) {
    case 1:
        snprintf(algorithm_name, name_size, "FCFS");
        *gantt = algo_fcfs(working, n);
        return 1;
    case 2:
        snprintf(algorithm_name, name_size, "SJF Non-Preemptive");
        *gantt = algo_sjf_np(working, n);
        return 1;
    case 3:
        snprintf(algorithm_name, name_size, "SRTF");
        *gantt = algo_sjf_p(working, n);
        return 1;
    case 4:
        snprintf(algorithm_name, name_size, "Round Robin q=%d", quantum);
        *gantt = algo_rr(working, n, quantum);
        return 1;
    case 5:
        snprintf(algorithm_name, name_size, "Priority Non-Preemptive");
        *gantt = algo_priority_np(working, n);
        return 1;
    case 6:
        snprintf(algorithm_name, name_size, "Priority Preemptive");
        *gantt = algo_priority_p(working, n);
        return 1;
    default:
        return 0;
    }
}

static void print_loaded(Process p[], int n)
{
    printf("\n  " FG_BGRN "✓" RST " Loaded " BOLD "%d" RST " process(es):\n", n);
    printf("  " FG_CYN "┌─────┬─────────┬───────┬──────────┐" RST "\n");
    printf("  " FG_CYN "│" RST BOLD " PID " RST
           FG_CYN "│" RST BOLD " Arrival " RST
           FG_CYN "│" RST BOLD " Burst " RST
           FG_CYN "│" RST BOLD " Priority " RST
           FG_CYN "│" RST "\n");
    printf("  " FG_CYN "├─────┼─────────┼───────┼──────────┤" RST "\n");
    for (int i = 0; i < n; i++) {
        printf("  " FG_CYN "│" RST " %s%-3d" RST
               " " FG_CYN "│" RST " %-7d"
               " " FG_CYN "│" RST " %-5d"
               " " FG_CYN "│" RST " %-8d"
               " " FG_CYN "│" RST "\n",
               get_pid_color(p[i].pid), p[i].pid,
               p[i].arrival_time, p[i].burst_time, p[i].priority);
    }
    printf("  " FG_CYN "└─────┴─────────┴───────┴──────────┘" RST "\n");
}

/* ==================================================================
 * Comparison Table (shown after "Run All")
 * ================================================================== */

static void print_comparison_table(AlgoResult r[], int n)
{
    /* find best (lowest) indices */
    int bw = 0, bt = 0, br = 0;
    for (int i = 1; i < n; i++) {
        if (r[i].m.avg_waiting_time    < r[bw].m.avg_waiting_time)    bw = i;
        if (r[i].m.avg_turnaround_time < r[bt].m.avg_turnaround_time) bt = i;
        if (r[i].m.avg_response_time   < r[br].m.avg_response_time)   br = i;
    }

    printf("\n");
    /* title */
    printf("  " FG_CYN "╔══════════════════════════════════════════════════════════════════╗" RST "\n");
    printf("  " FG_CYN "║" RST BOLD "%*s%s%*s" RST FG_CYN "║" RST "\n",
           18, "", "ALGORITHM COMPARISON SUMMARY", 17, "");
    /* column header separator */
    printf("  " FG_CYN "╠══════════════════════╦═════════╦═════════╦═════════╦══════════╣" RST "\n");
    /* header labels */
    printf("  " FG_CYN "║" RST BOLD " %-20s " RST
           FG_CYN "║" RST BOLD " %-7s " RST
           FG_CYN "║" RST BOLD " %-7s " RST
           FG_CYN "║" RST BOLD " %-7s " RST
           FG_CYN "║" RST BOLD " %-8s " RST
           FG_CYN "║" RST "\n",
           "Algorithm", "AvgWait", "Avg TAT", "AvgResp", "CPU Util");
    /* data separator */
    printf("  " FG_CYN "╠══════════════════════╬═════════╬═════════╬═════════╬══════════╣" RST "\n");

    for (int i = 0; i < n; i++) {
        /* algorithm name (coloured) */
        printf("  " FG_CYN "║" RST " %s%-20s" RST " " FG_CYN "║" RST,
               algo_colors[i], r[i].name);

        /* avg waiting */
        if (i == bw)
            printf(" " FG_BGRN BOLD "%7.2f" RST " ", r[i].m.avg_waiting_time);
        else
            printf(" %7.2f ", r[i].m.avg_waiting_time);
        printf(FG_CYN "║" RST);

        /* avg turnaround */
        if (i == bt)
            printf(" " FG_BGRN BOLD "%7.2f" RST " ", r[i].m.avg_turnaround_time);
        else
            printf(" %7.2f ", r[i].m.avg_turnaround_time);
        printf(FG_CYN "║" RST);

        /* avg response */
        if (i == br)
            printf(" " FG_BGRN BOLD "%7.2f" RST " ", r[i].m.avg_response_time);
        else
            printf(" %7.2f ", r[i].m.avg_response_time);
        printf(FG_CYN "║" RST);

        /* cpu utilisation */
        printf(" %7.2f%% ", r[i].m.cpu_utilization);
        printf(FG_CYN "║" RST "\n");
    }

    printf("  " FG_CYN "╚══════════════════════╩═════════╩═════════╩═════════╩══════════╝" RST "\n");

    /* winners */
    printf("\n");
    printf("  " FG_BGRN "★" RST " Best Avg Waiting Time:    " BOLD "%s" RST " (%.2f)\n",
           r[bw].name, r[bw].m.avg_waiting_time);
    printf("  " FG_BGRN "★" RST " Best Avg Turnaround Time: " BOLD "%s" RST " (%.2f)\n",
           r[bt].name, r[bt].m.avg_turnaround_time);
    printf("  " FG_BGRN "★" RST " Best Avg Response Time:   " BOLD "%s" RST " (%.2f)\n",
           r[br].name, r[br].m.avg_response_time);
}

/* ==================================================================
 * Bar Chart Visualisation
 * ================================================================== */

static void print_bar_chart(const char *title,
                            AlgoResult r[], int n, int metric)
{
    double vals[NUM_ALGOS];
    double max_val = 0;
    int    best    = 0;

    for (int i = 0; i < n; i++) {
        switch (metric) {
            case 0: vals[i] = r[i].m.avg_waiting_time;    break;
            case 1: vals[i] = r[i].m.avg_turnaround_time; break;
            case 2: vals[i] = r[i].m.avg_response_time;   break;
            default: vals[i] = 0;
        }
        if (vals[i] > max_val) max_val = vals[i];
        if (vals[i] < vals[best]) best = i;
    }

    printf("\n  " BOLD FG_BWHT "%s:" RST "\n\n", title);

    int bar_max = 30;
    for (int i = 0; i < n; i++) {
        double ratio = (max_val > 0) ? vals[i] / max_val : 0;
        int full = (int)(ratio * bar_max);
        int half = ((ratio * bar_max) - full) >= 0.5;

        printf("  %-16s %s", r[i].short_name, algo_colors[i]);
        for (int j = 0; j < full; j++) printf("█");
        if (half) printf("▌");
        printf(RST);

        int used = full + (half ? 1 : 0);
        for (int j = used; j <= bar_max; j++) printf(" ");
        printf("%6.2f", vals[i]);

        if (i == best)
            printf("  " FG_BGRN "★ Best" RST);
        printf("\n");
    }
}

/* ==================================================================
 * main
 * ================================================================== */
int main(void)
{
    Process  original[MAX_PROCESSES];
    Process  working[MAX_PROCESSES];
    int      n = 0, loaded = 0;
    GanttChart gantt;

    print_banner();

    while (1) {
        printf("\n");
        printf("  " FG_CYN "┌────────────────────────────────────────┐" RST "\n");
        printf("  " FG_CYN "│" RST BOLD "              Main  Menu                 " RST FG_CYN "│" RST "\n");
        printf("  " FG_CYN "├────────────────────────────────────────┤" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "1." RST "  Enter processes manually           " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "2." RST "  Load processes from file           " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "                                        " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "3." RST "  Run FCFS                           " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "4." RST "  Run SJF (Non-preemptive)           " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "5." RST "  Run SJF (Preemptive / SRTF)        " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "6." RST "  Run Round Robin                    " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "7." RST "  Run Priority (Non-preemptive)      " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BYEL "8." RST "  Run Priority (Preemptive)          " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "                                        " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BGRN "9." RST "  Run All & Compare                  " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BGRN "10." RST " Export SBench 6 ASCII timeline     " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "│" RST "  " FG_BRED "0." RST "  Exit                               " FG_CYN "│" RST "\n");
        printf("  " FG_CYN "└────────────────────────────────────────┘" RST "\n");
        printf("  Enter choice: ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("  " FG_BRED "✗" RST " Invalid input.\n");
            flush_stdin();
            continue;
        }

        /* ---- Exit ---- */
        if (choice == 0) {
            printf("\n  " FG_BGRN "Goodbye!" RST "\n\n");
            break;
        }

        /* ---- Input: manual ---- */
        if (choice == 1) {
            n = read_processes_terminal(original);
            if (n > 0) { loaded = 1; print_loaded(original, n); }
            continue;
        }

        /* ---- Input: file ---- */
        if (choice == 2) {
            char filename[256];
            printf("  Enter filename: ");
            scanf("%255s", filename);
            n = read_processes_file(original, filename);
            if (n > 0) { loaded = 1; print_loaded(original, n); }
            continue;
        }

        /* ---- Algorithms (require loaded data) ---- */
        if (!loaded) {
            printf("\n  " FG_BYEL "⚠" RST "  No processes loaded. Use option 1 or 2 first.\n");
            continue;
        }

        int quantum = 0;

        switch (choice) {

        case 3:  /* FCFS */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("First Come First Serve (FCFS)");
            gantt = algo_fcfs(working, n);
            show_results(working, n, &gantt);
            break;

        case 4:  /* SJF Non-Preemptive */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Shortest Job First (Non-Preemptive)");
            gantt = algo_sjf_np(working, n);
            show_results(working, n, &gantt);
            break;

        case 5:  /* SJF Preemptive (SRTF) */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Shortest Job First (Preemptive / SRTF)");
            gantt = algo_sjf_p(working, n);
            show_results(working, n, &gantt);
            break;

        case 6:  /* Round Robin */
            printf("  Enter time quantum: ");
            if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                printf("  " FG_BRED "✗" RST " Time quantum must be > 0.\n");
                flush_stdin();
                break;
            }
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Round Robin");
            printf("  Time Quantum: " BOLD "%d" RST "\n", quantum);
            gantt = algo_rr(working, n, quantum);
            show_results(working, n, &gantt);
            break;

        case 7:  /* Priority Non-Preemptive */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Priority Scheduling (Non-Preemptive)");
            printf("  " DIM "(Lower number = Higher priority)" RST "\n");
            gantt = algo_priority_np(working, n);
            show_results(working, n, &gantt);
            break;

        case 8:  /* Priority Preemptive */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Priority Scheduling (Preemptive)");
            printf("  " DIM "(Lower number = Higher priority)" RST "\n");
            gantt = algo_priority_p(working, n);
            show_results(working, n, &gantt);
            break;

        case 9: { /* ---- Run All & Compare ---- */
            AlgoResult results[NUM_ALGOS];
            int ac = 0;                     /* algo count */

            /* 1. FCFS */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("First Come First Serve (FCFS)");
            gantt = algo_fcfs(working, n);
            show_results(working, n, &gantt);
            strcpy(results[ac].name, "FCFS");
            strcpy(results[ac].short_name, "FCFS");
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* 2. SJF NP */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Shortest Job First (Non-Preemptive)");
            gantt = algo_sjf_np(working, n);
            show_results(working, n, &gantt);
            strcpy(results[ac].name, "SJF (Non-Preemptive)");
            strcpy(results[ac].short_name, "SJF (NP)");
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* 3. SJF P */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Shortest Job First (Preemptive / SRTF)");
            gantt = algo_sjf_p(working, n);
            show_results(working, n, &gantt);
            strcpy(results[ac].name, "SRTF");
            strcpy(results[ac].short_name, "SRTF");
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* 4. Round Robin */
            printf("\n  Enter time quantum for Round Robin: ");
            if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                printf("  " FG_BRED "✗" RST " Time quantum must be > 0.\n");
                flush_stdin();
                break;
            }
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Round Robin");
            printf("  Time Quantum: " BOLD "%d" RST "\n", quantum);
            gantt = algo_rr(working, n, quantum);
            show_results(working, n, &gantt);
            snprintf(results[ac].name, 32, "Round Robin (q=%d)", quantum);
            snprintf(results[ac].short_name, 16, "RR (q=%d)", quantum);
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* 5. Priority NP */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Priority Scheduling (Non-Preemptive)");
            printf("  " DIM "(Lower number = Higher priority)" RST "\n");
            gantt = algo_priority_np(working, n);
            show_results(working, n, &gantt);
            strcpy(results[ac].name, "Priority (NP)");
            strcpy(results[ac].short_name, "Priority (NP)");
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* 6. Priority P */
            copy_processes(working, original, n);
            reset_process_state(working, n);
            print_section("Priority Scheduling (Preemptive)");
            printf("  " DIM "(Lower number = Higher priority)" RST "\n");
            gantt = algo_priority_p(working, n);
            show_results(working, n, &gantt);
            strcpy(results[ac].name, "Priority (P)");
            strcpy(results[ac].short_name, "Priority (P)");
            results[ac].m = calculate_metrics(working, n, &gantt);
            ac++;

            /* ---- Comparison Summary ---- */
            print_comparison_table(results, ac);
            print_bar_chart("Average Waiting Time",    results, ac, 0);
            print_bar_chart("Average Turnaround Time", results, ac, 1);
            print_bar_chart("Average Response Time",   results, ac, 2);
            break;
        }

        case 10: { /* ---- Export SBench 6 ASCII timeline ---- */
            int export_choice;
            char filename[256];
            char algorithm_name[64];

            printf("\n");
            printf("  " BOLD FG_BWHT "SBench 6 ASCII Export" RST "\n");
            printf("  1. FCFS\n");
            printf("  2. SJF (Non-preemptive)\n");
            printf("  3. SJF (Preemptive / SRTF)\n");
            printf("  4. Round Robin\n");
            printf("  5. Priority (Non-preemptive)\n");
            printf("  6. Priority (Preemptive)\n");
            printf("  Select algorithm to export: ");

            if (scanf("%d", &export_choice) != 1) {
                printf("  " FG_BRED "✗" RST " Invalid input.\n");
                flush_stdin();
                break;
            }

            quantum = 0;
            if (export_choice == 4) {
                printf("  Enter time quantum: ");
                if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                    printf("  " FG_BRED "✗" RST " Time quantum must be > 0.\n");
                    flush_stdin();
                    break;
                }
            }

            printf("  Output filename (*.txt): ");
            scanf("%255s", filename);

            if (!build_gantt_for_choice(export_choice, original, working, n,
                                        quantum, &gantt,
                                        algorithm_name, sizeof(algorithm_name))) {
                printf("  " FG_BRED "✗" RST " Invalid algorithm choice.\n");
                break;
            }

            if (export_sbench6_ascii(original, n, &gantt, filename)) {
                int samples = gantt.entries[gantt.count - 1].end_time
                            - gantt.entries[0].start_time;
                printf("\n  " FG_BGRN "✓" RST " Exported " BOLD "%s" RST
                       " timeline to " BOLD "%s" RST "\n",
                       algorithm_name, filename);
                printf("  Columns: time, cpu_pid");
                for (int i = 0; i < n; i++)
                printf(", P%d_active", original[i].pid);
                printf("\n");
                printf("  SBench 6 import hint: ASCII import, tab delimiter, "
                       "%d samples, sample rate 1 Hz/unit.\n", samples);
            } else {
                printf("  " FG_BRED "✗" RST " Could not write '%s'.\n", filename);
            }
            break;
        }

        default:
            printf("  " FG_BRED "✗" RST " Invalid choice.\n");
        }
    }

    return 0;
}
