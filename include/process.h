/*
 * process.h
 * Data structures for the CPU Scheduling Simulator
 */

#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES   100
#define MAX_GANTT       10000
#define MAX_QUEUE       10000

/* ---- Process Control Block ---- */
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int waiting_time;
    int turnaround_time;
    int response_time;
    int completion_time;
    int started;            /* 0 = not yet run, 1 = has started */
} Process;

/* ---- Gantt Chart Entry ---- */
typedef struct {
    int pid;                /* -1 for CPU idle */
    int start_time;
    int end_time;
} GanttEntry;

/* ---- Gantt Chart ---- */
typedef struct {
    GanttEntry entries[MAX_GANTT];
    int count;
} GanttChart;

/* ---- Scheduling Metrics ---- */
typedef struct {
    double avg_waiting_time;
    double avg_turnaround_time;
    double avg_response_time;
    double cpu_utilization;
    double throughput;
} Metrics;

#endif /* PROCESS_H */
