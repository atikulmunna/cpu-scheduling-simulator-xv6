/*
 * algorithms.c
 * Implementation of all six CPU scheduling algorithms.
 *
 *   1. FCFS               – First Come First Serve
 *   2. SJF Non-Preemptive – Shortest Job First
 *   3. SJF Preemptive     – Shortest Remaining Time First (SRTF)
 *   4. Round Robin         – Fixed time-quantum circular queue
 *   5. Priority Non-Preemptive
 *   6. Priority Preemptive
 *
 * Convention: lower priority number = higher priority.
 */

#include <stdio.h>
#include <limits.h>
#include "scheduler.h"

/* ------------------------------------------------------------------
 * Helper: append a Gantt entry, merging consecutive same-PID entries
 * ------------------------------------------------------------------ */
static void gantt_add(GanttChart *g, int pid, int start, int end)
{
    if (g->count > 0 && g->entries[g->count - 1].pid == pid) {
        g->entries[g->count - 1].end_time = end;
    } else if (g->count < MAX_GANTT) {
        g->entries[g->count].pid        = pid;
        g->entries[g->count].start_time = start;
        g->entries[g->count].end_time   = end;
        g->count++;
    }
}

/* ==================================================================
 * 1. FCFS – First Come First Serve
 * ================================================================== */
GanttChart algo_fcfs(Process p[], int n)
{
    GanttChart g = { .count = 0 };
    sort_by_arrival(p, n);

    int t = 0;
    for (int i = 0; i < n; i++) {
        /* idle gap */
        if (t < p[i].arrival_time) {
            gantt_add(&g, -1, t, p[i].arrival_time);
            t = p[i].arrival_time;
        }
        p[i].response_time   = t - p[i].arrival_time;
        gantt_add(&g, p[i].pid, t, t + p[i].burst_time);
        t += p[i].burst_time;
        p[i].completion_time = t;
        p[i].turnaround_time = t - p[i].arrival_time;
        p[i].waiting_time    = p[i].turnaround_time - p[i].burst_time;
        p[i].remaining_time  = 0;
    }
    return g;
}

/* ==================================================================
 * 2. SJF Non-Preemptive
 * ================================================================== */
GanttChart algo_sjf_np(Process p[], int n)
{
    GanttChart g = { .count = 0 };
    int done[MAX_PROCESSES] = {0};
    int completed = 0, t = 0;

    while (completed < n) {
        int idx = -1, best = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival_time <= t) {
                if (p[i].burst_time < best ||
                    (p[i].burst_time == best && idx >= 0 &&
                     p[i].arrival_time < p[idx].arrival_time)) {
                    best = p[i].burst_time;
                    idx  = i;
                }
            }
        }

        if (idx == -1) {                        /* CPU idle */
            int next = INT_MAX;
            for (int i = 0; i < n; i++)
                if (!done[i] && p[i].arrival_time < next)
                    next = p[i].arrival_time;
            gantt_add(&g, -1, t, next);
            t = next;
            continue;
        }

        p[idx].response_time   = t - p[idx].arrival_time;
        gantt_add(&g, p[idx].pid, t, t + p[idx].burst_time);
        t += p[idx].burst_time;
        p[idx].completion_time = t;
        p[idx].turnaround_time = t - p[idx].arrival_time;
        p[idx].waiting_time    = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].remaining_time  = 0;
        done[idx] = 1;
        completed++;
    }
    return g;
}

/* ==================================================================
 * 3. SJF Preemptive (SRTF – Shortest Remaining Time First)
 * ================================================================== */
GanttChart algo_sjf_p(Process p[], int n)
{
    GanttChart g = { .count = 0 };
    int completed = 0, t = 0;

    for (int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        p[i].started = 0;
    }

    while (completed < n) {
        int idx = -1, best = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining_time > 0 && p[i].arrival_time <= t) {
                if (p[i].remaining_time < best ||
                    (p[i].remaining_time == best && idx >= 0 &&
                     p[i].arrival_time < p[idx].arrival_time)) {
                    best = p[i].remaining_time;
                    idx  = i;
                }
            }
        }

        if (idx == -1) {
            int next = INT_MAX;
            for (int i = 0; i < n; i++)
                if (p[i].remaining_time > 0 && p[i].arrival_time < next)
                    next = p[i].arrival_time;
            gantt_add(&g, -1, t, next);
            t = next;
            continue;
        }

        if (!p[idx].started) {
            p[idx].response_time = t - p[idx].arrival_time;
            p[idx].started = 1;
        }

        gantt_add(&g, p[idx].pid, t, t + 1);
        p[idx].remaining_time--;
        t++;

        if (p[idx].remaining_time == 0) {
            p[idx].completion_time = t;
            p[idx].turnaround_time = t - p[idx].arrival_time;
            p[idx].waiting_time    = p[idx].turnaround_time - p[idx].burst_time;
            completed++;
        }
    }
    return g;
}

/* ==================================================================
 * 4. Round Robin
 * ================================================================== */
GanttChart algo_rr(Process p[], int n, int quantum)
{
    GanttChart g = { .count = 0 };
    sort_by_arrival(p, n);

    for (int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        p[i].started = 0;
    }

    int queue[MAX_QUEUE], front = 0, rear = 0;
    int completed = 0, t = 0, np = 0;   /* np = next process index */

    /* enqueue processes arriving at time 0 */
    while (np < n && p[np].arrival_time <= t)
        queue[rear++] = np++;

    /* if nothing at t=0, jump to first arrival */
    if (front == rear && np < n) {
        gantt_add(&g, -1, t, p[np].arrival_time);
        t = p[np].arrival_time;
        while (np < n && p[np].arrival_time <= t)
            queue[rear++] = np++;
    }

    while (completed < n) {
        if (front == rear) {
            if (np < n) {
                gantt_add(&g, -1, t, p[np].arrival_time);
                t = p[np].arrival_time;
                while (np < n && p[np].arrival_time <= t)
                    queue[rear++] = np++;
            }
            continue;
        }

        int i = queue[front++];

        if (!p[i].started) {
            p[i].response_time = t - p[i].arrival_time;
            p[i].started = 1;
        }

        int exec = (p[i].remaining_time < quantum)
                        ? p[i].remaining_time : quantum;

        gantt_add(&g, p[i].pid, t, t + exec);
        t += exec;
        p[i].remaining_time -= exec;

        /* enqueue new arrivals BEFORE re-adding current process */
        while (np < n && p[np].arrival_time <= t)
            queue[rear++] = np++;

        if (p[i].remaining_time > 0) {
            queue[rear++] = i;          /* back of queue */
        } else {
            p[i].completion_time = t;
            p[i].turnaround_time = t - p[i].arrival_time;
            p[i].waiting_time    = p[i].turnaround_time - p[i].burst_time;
            completed++;
        }
    }
    return g;
}

/* ==================================================================
 * 5. Priority Non-Preemptive  (lower number = higher priority)
 * ================================================================== */
GanttChart algo_priority_np(Process p[], int n)
{
    GanttChart g = { .count = 0 };
    int done[MAX_PROCESSES] = {0};
    int completed = 0, t = 0;

    while (completed < n) {
        int idx = -1, best = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival_time <= t) {
                if (p[i].priority < best ||
                    (p[i].priority == best && idx >= 0 &&
                     p[i].arrival_time < p[idx].arrival_time)) {
                    best = p[i].priority;
                    idx  = i;
                }
            }
        }

        if (idx == -1) {
            int next = INT_MAX;
            for (int i = 0; i < n; i++)
                if (!done[i] && p[i].arrival_time < next)
                    next = p[i].arrival_time;
            gantt_add(&g, -1, t, next);
            t = next;
            continue;
        }

        p[idx].response_time   = t - p[idx].arrival_time;
        gantt_add(&g, p[idx].pid, t, t + p[idx].burst_time);
        t += p[idx].burst_time;
        p[idx].completion_time = t;
        p[idx].turnaround_time = t - p[idx].arrival_time;
        p[idx].waiting_time    = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].remaining_time  = 0;
        done[idx] = 1;
        completed++;
    }
    return g;
}

/* ==================================================================
 * 6. Priority Preemptive  (lower number = higher priority)
 * ================================================================== */
GanttChart algo_priority_p(Process p[], int n)
{
    GanttChart g = { .count = 0 };
    int completed = 0, t = 0;

    for (int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        p[i].started = 0;
    }

    while (completed < n) {
        int idx = -1, best = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining_time > 0 && p[i].arrival_time <= t) {
                if (p[i].priority < best ||
                    (p[i].priority == best && idx >= 0 &&
                     p[i].arrival_time < p[idx].arrival_time)) {
                    best = p[i].priority;
                    idx  = i;
                }
            }
        }

        if (idx == -1) {
            int next = INT_MAX;
            for (int i = 0; i < n; i++)
                if (p[i].remaining_time > 0 && p[i].arrival_time < next)
                    next = p[i].arrival_time;
            gantt_add(&g, -1, t, next);
            t = next;
            continue;
        }

        if (!p[idx].started) {
            p[idx].response_time = t - p[idx].arrival_time;
            p[idx].started = 1;
        }

        gantt_add(&g, p[idx].pid, t, t + 1);
        p[idx].remaining_time--;
        t++;

        if (p[idx].remaining_time == 0) {
            p[idx].completion_time = t;
            p[idx].turnaround_time = t - p[idx].arrival_time;
            p[idx].waiting_time    = p[idx].turnaround_time - p[idx].burst_time;
            completed++;
        }
    }
    return g;
}
