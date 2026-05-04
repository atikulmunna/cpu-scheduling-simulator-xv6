/*
 * cpusched.c
 * xv6-riscv user program version of the CPU Scheduling Simulator.
 *
 * Copy this file into xv6-riscv/user/cpusched.c and add
 * $U/_cpusched to UPROGS in the xv6 Makefile.
 */

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_PROCESSES 10
#define MAX_GANTT 64
#define NOINLINE __attribute__((noinline))

typedef struct {
  int pid;
  int arrival;
  int burst;
  int remaining;
  int priority;
  int waiting;
  int turnaround;
  int response;
  int completion;
  int started;
} Process;

typedef struct {
  int pid;
  int start;
  int end;
} GanttEntry;

typedef struct {
  GanttEntry e[MAX_GANTT];
  int count;
} GanttChart;

typedef struct {
  char *name;
  int avg_wait;
  int avg_turnaround;
  int avg_response;
  int cpu_util;
} AlgoResult;

static NOINLINE int
read_int(char *prompt)
{
  char buf[32];
  printf("%s", prompt);
  gets(buf, sizeof(buf));
  return atoi(buf);
}

static void
copy_processes(Process dst[], Process src[], int n)
{
  int i;
  for (i = 0; i < n; i++)
    dst[i] = src[i];
}

static void
reset_processes(Process p[], int n)
{
  int i;
  for (i = 0; i < n; i++) {
    p[i].remaining = p[i].burst;
    p[i].waiting = 0;
    p[i].turnaround = 0;
    p[i].response = 0;
    p[i].completion = 0;
    p[i].started = 0;
  }
}

static NOINLINE void
sort_by_arrival(Process p[], int n)
{
  int i, j;
  for (i = 0; i < n - 1; i++) {
    for (j = 0; j < n - i - 1; j++) {
      if (p[j].arrival > p[j + 1].arrival ||
          (p[j].arrival == p[j + 1].arrival && p[j].pid > p[j + 1].pid)) {
        Process tmp = p[j];
        p[j] = p[j + 1];
        p[j + 1] = tmp;
      }
    }
  }
}

static void
gantt_add(GanttChart *g, int pid, int start, int end)
{
  if (start == end)
    return;
  if (g->count > 0 && g->e[g->count - 1].pid == pid) {
    g->e[g->count - 1].end = end;
  } else if (g->count < MAX_GANTT) {
    g->e[g->count].pid = pid;
    g->e[g->count].start = start;
    g->e[g->count].end = end;
    g->count++;
  }
}

static NOINLINE GanttChart
algo_fcfs(Process p[], int n)
{
  GanttChart g;
  int i, t = 0;
  g.count = 0;
  sort_by_arrival(p, n);
  for (i = 0; i < n; i++) {
    if (t < p[i].arrival) {
      gantt_add(&g, -1, t, p[i].arrival);
      t = p[i].arrival;
    }
    p[i].response = t - p[i].arrival;
    gantt_add(&g, p[i].pid, t, t + p[i].burst);
    t += p[i].burst;
    p[i].completion = t;
    p[i].turnaround = t - p[i].arrival;
    p[i].waiting = p[i].turnaround - p[i].burst;
    p[i].remaining = 0;
  }
  return g;
}

static NOINLINE GanttChart
algo_sjf_np(Process p[], int n)
{
  GanttChart g;
  int done[MAX_PROCESSES];
  int i, completed = 0, t = 0;
  g.count = 0;
  for (i = 0; i < MAX_PROCESSES; i++)
    done[i] = 0;

  while (completed < n) {
    int idx = -1, best = 2147483647, next = 2147483647;
    for (i = 0; i < n; i++) {
      if (!done[i] && p[i].arrival <= t &&
          (p[i].burst < best ||
           (p[i].burst == best && idx >= 0 && p[i].arrival < p[idx].arrival))) {
        best = p[i].burst;
        idx = i;
      }
      if (!done[i] && p[i].arrival < next)
        next = p[i].arrival;
    }
    if (idx < 0) {
      gantt_add(&g, -1, t, next);
      t = next;
      continue;
    }
    p[idx].response = t - p[idx].arrival;
    gantt_add(&g, p[idx].pid, t, t + p[idx].burst);
    t += p[idx].burst;
    p[idx].completion = t;
    p[idx].turnaround = t - p[idx].arrival;
    p[idx].waiting = p[idx].turnaround - p[idx].burst;
    p[idx].remaining = 0;
    done[idx] = 1;
    completed++;
  }
  return g;
}

static NOINLINE GanttChart
algo_priority_np(Process p[], int n)
{
  GanttChart g;
  int done[MAX_PROCESSES];
  int i, completed = 0, t = 0;
  g.count = 0;
  for (i = 0; i < MAX_PROCESSES; i++)
    done[i] = 0;

  while (completed < n) {
    int idx = -1, best = 2147483647, next = 2147483647;
    for (i = 0; i < n; i++) {
      if (!done[i] && p[i].arrival <= t &&
          (p[i].priority < best ||
           (p[i].priority == best && idx >= 0 && p[i].arrival < p[idx].arrival))) {
        best = p[i].priority;
        idx = i;
      }
      if (!done[i] && p[i].arrival < next)
        next = p[i].arrival;
    }
    if (idx < 0) {
      gantt_add(&g, -1, t, next);
      t = next;
      continue;
    }
    p[idx].response = t - p[idx].arrival;
    gantt_add(&g, p[idx].pid, t, t + p[idx].burst);
    t += p[idx].burst;
    p[idx].completion = t;
    p[idx].turnaround = t - p[idx].arrival;
    p[idx].waiting = p[idx].turnaround - p[idx].burst;
    p[idx].remaining = 0;
    done[idx] = 1;
    completed++;
  }
  return g;
}

static NOINLINE GanttChart
algo_srtf(Process p[], int n)
{
  GanttChart g;
  int i, completed = 0, t = 0;
  g.count = 0;
  for (i = 0; i < n; i++) {
    p[i].remaining = p[i].burst;
    p[i].started = 0;
  }

  while (completed < n) {
    int idx = -1, best = 2147483647, next = 2147483647;
    for (i = 0; i < n; i++) {
      if (p[i].remaining > 0 && p[i].arrival <= t &&
          (p[i].remaining < best ||
           (p[i].remaining == best && idx >= 0 && p[i].arrival < p[idx].arrival))) {
        best = p[i].remaining;
        idx = i;
      }
      if (p[i].remaining > 0 && p[i].arrival < next)
        next = p[i].arrival;
    }
    if (idx < 0) {
      gantt_add(&g, -1, t, next);
      t = next;
      continue;
    }
    if (!p[idx].started) {
      p[idx].response = t - p[idx].arrival;
      p[idx].started = 1;
    }
    gantt_add(&g, p[idx].pid, t, t + 1);
    p[idx].remaining--;
    t++;
    if (p[idx].remaining == 0) {
      p[idx].completion = t;
      p[idx].turnaround = t - p[idx].arrival;
      p[idx].waiting = p[idx].turnaround - p[idx].burst;
      completed++;
    }
  }
  return g;
}

static NOINLINE GanttChart
algo_priority_p(Process p[], int n)
{
  GanttChart g;
  int i, completed = 0, t = 0;
  g.count = 0;
  for (i = 0; i < n; i++) {
    p[i].remaining = p[i].burst;
    p[i].started = 0;
  }

  while (completed < n) {
    int idx = -1, best = 2147483647, next = 2147483647;
    for (i = 0; i < n; i++) {
      if (p[i].remaining > 0 && p[i].arrival <= t &&
          (p[i].priority < best ||
           (p[i].priority == best && idx >= 0 && p[i].arrival < p[idx].arrival))) {
        best = p[i].priority;
        idx = i;
      }
      if (p[i].remaining > 0 && p[i].arrival < next)
        next = p[i].arrival;
    }
    if (idx < 0) {
      gantt_add(&g, -1, t, next);
      t = next;
      continue;
    }
    if (!p[idx].started) {
      p[idx].response = t - p[idx].arrival;
      p[idx].started = 1;
    }
    gantt_add(&g, p[idx].pid, t, t + 1);
    p[idx].remaining--;
    t++;
    if (p[idx].remaining == 0) {
      p[idx].completion = t;
      p[idx].turnaround = t - p[idx].arrival;
      p[idx].waiting = p[idx].turnaround - p[idx].burst;
      completed++;
    }
  }
  return g;
}

static NOINLINE GanttChart
algo_rr(Process p[], int n, int quantum)
{
  GanttChart g;
  int queue[128];
  int front = 0, rear = 0, completed = 0, t = 0, nextp = 0;
  int i;
  g.count = 0;
  sort_by_arrival(p, n);
  for (i = 0; i < n; i++) {
    p[i].remaining = p[i].burst;
    p[i].started = 0;
  }
  while (nextp < n && p[nextp].arrival <= t)
    queue[rear++] = nextp++;
  if (front == rear && nextp < n) {
    gantt_add(&g, -1, t, p[nextp].arrival);
    t = p[nextp].arrival;
    while (nextp < n && p[nextp].arrival <= t)
      queue[rear++] = nextp++;
  }

  while (completed < n) {
    int idx, exec;
    if (front == rear) {
      gantt_add(&g, -1, t, p[nextp].arrival);
      t = p[nextp].arrival;
      while (nextp < n && p[nextp].arrival <= t)
        queue[rear++] = nextp++;
      continue;
    }
    idx = queue[front++];
    if (!p[idx].started) {
      p[idx].response = t - p[idx].arrival;
      p[idx].started = 1;
    }
    exec = p[idx].remaining < quantum ? p[idx].remaining : quantum;
    gantt_add(&g, p[idx].pid, t, t + exec);
    t += exec;
    p[idx].remaining -= exec;
    while (nextp < n && p[nextp].arrival <= t)
      queue[rear++] = nextp++;
    if (p[idx].remaining > 0) {
      queue[rear++] = idx;
    } else {
      p[idx].completion = t;
      p[idx].turnaround = t - p[idx].arrival;
      p[idx].waiting = p[idx].turnaround - p[idx].burst;
      completed++;
    }
  }
  return g;
}

static void
print_fixed2(int centi)
{
  if (centi < 0) {
    printf("-");
    centi = -centi;
  }
  printf("%d.%d%d", centi / 100, (centi / 10) % 10, centi % 10);
}

static NOINLINE void
calculate_metrics(Process p[], int n, GanttChart *g,
                  int *avg_wait, int *avg_turnaround,
                  int *avg_response, int *cpu_util)
{
  int i, sumw = 0, sumt = 0, sumr = 0, burst = 0;
  int total;

  for (i = 0; i < n; i++) {
    sumw += p[i].waiting;
    sumt += p[i].turnaround;
    sumr += p[i].response;
    burst += p[i].burst;
  }

  total = g->e[g->count - 1].end - g->e[0].start;
  *avg_wait = (sumw * 100) / n;
  *avg_turnaround = (sumt * 100) / n;
  *avg_response = (sumr * 100) / n;
  *cpu_util = total > 0 ? (burst * 10000) / total : 0;
}

static NOINLINE void
print_gantt(GanttChart *g)
{
  int i;
  printf("\nGantt Chart:\n");
  for (i = 0; i < g->count; i++) {
    if (g->e[i].pid < 0)
      printf("| IDLE ");
    else
      printf("| P%d ", g->e[i].pid);
  }
  printf("|\n");
  for (i = 0; i < g->count; i++)
    printf("%d\t", g->e[i].start);
  if (g->count > 0)
    printf("%d", g->e[g->count - 1].end);
  printf("\n");
}

static NOINLINE void
print_table(Process p[], int n)
{
  int i;
  printf("\nPID\tArr\tBurst\tPri\tWait\tTAT\tResp\n");
  for (i = 0; i < n; i++) {
    printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
           p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
           p[i].waiting, p[i].turnaround, p[i].response);
  }
}

static NOINLINE void
print_loaded_processes(Process p[], int n)
{
  int i;
  printf("\nLoaded processes:\n");
  printf("PID\tArr\tBurst\tPri\n");
  for (i = 0; i < n; i++) {
    printf("P%d\t%d\t%d\t%d\n",
           p[i].pid, p[i].arrival, p[i].burst, p[i].priority);
  }
}

static NOINLINE void
print_metrics(Process p[], int n, GanttChart *g)
{
  int i, burst = 0;
  int total, avgw, avgt, avgr, util, thru;
  for (i = 0; i < n; i++)
    burst += p[i].burst;

  total = g->e[g->count - 1].end - g->e[0].start;
  thru = total > 0 ? (n * 10000) / total : 0;
  calculate_metrics(p, n, g, &avgw, &avgt, &avgr, &util);

  printf("\nMetrics:\n");
  printf("Average waiting: ");
  print_fixed2(avgw);
  printf("\nAverage turnaround: ");
  print_fixed2(avgt);
  printf("\nAverage response: ");
  print_fixed2(avgr);
  printf("\nCPU utilization: ");
  print_fixed2(util);
  printf("%%\nThroughput: ");
  print_fixed2(thru);
  printf(" proc/unit\n");
}

static int
load_sample(Process p[])
{
  p[0] = (Process){1, 0, 5, 5, 2, 0, 0, 0, 0, 0};
  p[1] = (Process){2, 1, 3, 3, 1, 0, 0, 0, 0, 0};
  p[2] = (Process){3, 2, 8, 8, 3, 0, 0, 0, 0, 0};
  p[3] = (Process){4, 3, 6, 6, 4, 0, 0, 0, 0, 0};
  p[4] = (Process){5, 4, 4, 4, 2, 0, 0, 0, 0, 0};
  return 5;
}

static NOINLINE int
read_manual(Process p[])
{
  int n, i;
  n = read_int("Number of processes (1-10): ");
  if (n < 1 || n > MAX_PROCESSES) {
    printf("Invalid process count\n");
    return 0;
  }
  for (i = 0; i < n; i++) {
    printf("\nProcess %d\n", i + 1);
    p[i].pid = read_int("PID: ");
    p[i].arrival = read_int("Arrival: ");
    p[i].burst = read_int("Burst: ");
    p[i].priority = read_int("Priority (lower is higher): ");
    if (p[i].arrival < 0 || p[i].burst <= 0) {
      printf("Invalid arrival or burst\n");
      return 0;
    }
    p[i].remaining = p[i].burst;
    p[i].waiting = p[i].turnaround = p[i].response = 0;
    p[i].completion = p[i].started = 0;
  }
  return n;
}

static NOINLINE void
run_algorithm(int choice, Process original[], int n)
{
  Process p[MAX_PROCESSES];
  GanttChart g;
  int quantum;
  copy_processes(p, original, n);
  reset_processes(p, n);

  if (choice == 1) {
    printf("\nFCFS\n");
    g = algo_fcfs(p, n);
  } else if (choice == 2) {
    printf("\nSJF Non-Preemptive\n");
    g = algo_sjf_np(p, n);
  } else if (choice == 3) {
    printf("\nSRTF\n");
    g = algo_srtf(p, n);
  } else if (choice == 4) {
    quantum = read_int("Time quantum: ");
    if (quantum <= 0) {
      printf("Invalid quantum\n");
      return;
    }
    printf("\nRound Robin\n");
    g = algo_rr(p, n, quantum);
  } else if (choice == 5) {
    printf("\nPriority Non-Preemptive\n");
    g = algo_priority_np(p, n);
  } else if (choice == 6) {
    printf("\nPriority Preemptive\n");
    g = algo_priority_p(p, n);
  } else {
    printf("Invalid algorithm\n");
    return;
  }

  print_gantt(&g);
  print_table(p, n);
  print_metrics(p, n, &g);
}

static NOINLINE GanttChart
run_algorithm_only(int choice, Process p[], int n, int quantum)
{
  if (choice == 1)
    return algo_fcfs(p, n);
  if (choice == 2)
    return algo_sjf_np(p, n);
  if (choice == 3)
    return algo_srtf(p, n);
  if (choice == 4)
    return algo_rr(p, n, quantum);
  if (choice == 5)
    return algo_priority_np(p, n);
  return algo_priority_p(p, n);
}

static NOINLINE void
print_comparison(AlgoResult r[], int n)
{
  int i, bw = 0, bt = 0, br = 0;

  for (i = 1; i < n; i++) {
    if (r[i].avg_wait < r[bw].avg_wait)
      bw = i;
    if (r[i].avg_turnaround < r[bt].avg_turnaround)
      bt = i;
    if (r[i].avg_response < r[br].avg_response)
      br = i;
  }

  printf("\nAlgorithm Comparison Summary\n");
  printf("Algorithm\tWait\tTAT\tResp\tCPU%%\n");
  for (i = 0; i < n; i++) {
    printf("%s\t", r[i].name);
    print_fixed2(r[i].avg_wait);
    printf("\t");
    print_fixed2(r[i].avg_turnaround);
    printf("\t");
    print_fixed2(r[i].avg_response);
    printf("\t");
    print_fixed2(r[i].cpu_util);
    printf("\n");
  }

  printf("\nBest Avg Waiting: %s (", r[bw].name);
  print_fixed2(r[bw].avg_wait);
  printf(")\nBest Avg Turnaround: %s (", r[bt].name);
  print_fixed2(r[bt].avg_turnaround);
  printf(")\nBest Avg Response: %s (", r[br].name);
  print_fixed2(r[br].avg_response);
  printf(")\n");
}

static NOINLINE void
print_bar_chart(char *title, AlgoResult r[], int n, int metric)
{
  int i, j, max = 0, best = 0;
  int values[6];

  for (i = 0; i < n; i++) {
    if (metric == 0)
      values[i] = r[i].avg_wait;
    else if (metric == 1)
      values[i] = r[i].avg_turnaround;
    else
      values[i] = r[i].avg_response;

    if (values[i] > max)
      max = values[i];
    if (values[i] < values[best])
      best = i;
  }

  printf("\n%s\n", title);
  for (i = 0; i < n; i++) {
    int bars = max > 0 ? (values[i] * 24) / max : 0;
    printf("%s\t", r[i].name);
    for (j = 0; j < bars; j++)
      printf("#");
    printf(" ");
    print_fixed2(values[i]);
    if (i == best)
      printf(" best");
    printf("\n");
  }
}

static NOINLINE void
run_all_compare(Process original[], int n)
{
  Process p[MAX_PROCESSES];
  GanttChart g;
  AlgoResult r[6];
  char *names[6] = {
    "FCFS", "SJF-NP", "SRTF", "RR", "Pri-NP", "Pri-P"
  };
  int i, quantum;

  quantum = read_int("Time quantum for Round Robin: ");
  if (quantum <= 0) {
    printf("Invalid quantum\n");
    return;
  }

  for (i = 0; i < 6; i++) {
    copy_processes(p, original, n);
    reset_processes(p, n);

    printf("\n%s\n", names[i]);
    if (i == 3)
      printf("Time quantum: %d\n", quantum);

    g = run_algorithm_only(i + 1, p, n, quantum);
    print_gantt(&g);
    print_table(p, n);
    print_metrics(p, n, &g);

    r[i].name = names[i];
    calculate_metrics(p, n, &g, &r[i].avg_wait,
                      &r[i].avg_turnaround,
                      &r[i].avg_response,
                      &r[i].cpu_util);
  }

  print_comparison(r, 6);
  print_bar_chart("Average Waiting Time", r, 6, 0);
  print_bar_chart("Average Turnaround Time", r, 6, 1);
  print_bar_chart("Average Response Time", r, 6, 2);
}

int
main(int argc, char *argv[])
{
  Process original[MAX_PROCESSES];
  int loaded = 0;
  int n = 0;
  int choice;

  (void)argc;
  (void)argv;

  printf("\nCPU Scheduling Simulator for xv6\n");
  printf("Lower priority number means higher priority.\n");

  for (;;) {
    printf("\nMenu:\n");
    printf("1. Load sample data\n");
    printf("2. Enter data manually\n");
    printf("3. Run FCFS\n");
    printf("4. Run SJF Non-Preemptive\n");
    printf("5. Run SRTF\n");
    printf("6. Run Round Robin\n");
    printf("7. Run Priority Non-Preemptive\n");
    printf("8. Run Priority Preemptive\n");
    printf("9. Run All and Compare\n");
    printf("0. Exit\n");
    choice = read_int("Choice: ");

    if (choice == 0)
      exit(0);
    if (choice == 1) {
      n = load_sample(original);
      loaded = 1;
      printf("Loaded sample data (%d processes)\n", n);
      print_loaded_processes(original, n);
      continue;
    }
    if (choice == 2) {
      n = read_manual(original);
      loaded = n > 0;
      if (loaded)
        print_loaded_processes(original, n);
      continue;
    }
    if (!loaded) {
      printf("Load process data first\n");
      continue;
    }
    if (choice >= 3 && choice <= 8)
      run_algorithm(choice - 2, original, n);
    else if (choice == 9)
      run_all_compare(original, n);
    else
      printf("Invalid choice\n");
  }
}
