/*
 * scheduler.h
 * Function declarations for the CPU Scheduling Simulator
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

/* ---- Scheduling Algorithms (algorithms.c) ---- */
GanttChart algo_fcfs(Process processes[], int n);
GanttChart algo_sjf_np(Process processes[], int n);
GanttChart algo_sjf_p(Process processes[], int n);
GanttChart algo_rr(Process processes[], int n, int quantum);
GanttChart algo_priority_np(Process processes[], int n);
GanttChart algo_priority_p(Process processes[], int n);

/* ---- Metrics (metrics.c) ---- */
Metrics calculate_metrics(Process processes[], int n, GanttChart *gantt);
void    print_metrics(Metrics *m);

/* ---- Display (scheduler.c) ---- */
void print_process_table(Process processes[], int n);
void print_gantt_chart(GanttChart *gantt);
int  export_sbench6_ascii(const Process processes[], int n,
                           const GanttChart *gantt,
                           const char *filename);

/* ---- Input (scheduler.c) ---- */
int read_processes_terminal(Process processes[]);
int read_processes_file(Process processes[], const char *filename);

/* ---- Utility (scheduler.c) ---- */
void copy_processes(Process dest[], const Process src[], int n);
void sort_by_arrival(Process processes[], int n);
void reset_process_state(Process processes[], int n);

#endif /* SCHEDULER_H */
