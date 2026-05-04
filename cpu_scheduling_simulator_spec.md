# CPU Scheduling Simulator

**Operating Systems Course Project Specification**

## 1. Project Overview

The CPU Scheduling Simulator is a Linux-based command-line application
that demonstrates how an operating system schedules processes on a CPU.
The project simulates multiple classical CPU scheduling algorithms and
allows users to visualize their behavior and performance metrics.

Modern operating systems must manage multiple processes competing for
CPU time. Scheduling algorithms determine which process runs at any
given time. This project allows students to simulate these algorithms,
observe scheduling decisions, and evaluate their efficiency through
metrics such as waiting time, turnaround time, and CPU utilization.

The simulator will accept process information as input, apply selected
scheduling algorithms, generate execution timelines (Gantt charts), and
calculate performance statistics.

This project reinforces fundamental operating system concepts such as
process management, scheduling policies, and system performance
evaluation.

------------------------------------------------------------------------

# 2. Project Objectives

The primary objectives of this project are:

-   Understand CPU scheduling mechanisms used in operating systems
-   Implement and compare classical scheduling algorithms
-   Simulate process execution timelines
-   Calculate scheduling performance metrics
-   Gain experience working in Linux using system-level programming

------------------------------------------------------------------------

# 3. Learning Outcomes

After completing this project, students should be able to:

-   Explain the role of CPU scheduling in operating systems
-   Implement multiple scheduling algorithms
-   Analyze scheduling performance metrics
-   Simulate process lifecycle behavior
-   Work with structured input/output in Linux CLI applications

------------------------------------------------------------------------

# 4. Target Platform

-   Operating System: Linux
-   Programming Language: C or C++
-   Interface: Command Line Interface (CLI)

------------------------------------------------------------------------

# 5. System Architecture

The simulator consists of the following major modules:

### Input Module

Responsible for collecting process data such as: - Process ID - Arrival
Time - Burst Time - Priority (if applicable)

Input may be provided via: - Terminal input - Configuration file

### Scheduler Module

Implements CPU scheduling algorithms and determines execution order.

### Simulation Engine

Simulates CPU execution time and generates process timelines.

### Metrics Module

Calculates scheduling statistics such as: - Waiting time - Turnaround
time - Response time - CPU utilization

### Visualization Module

Generates a textual Gantt chart representing process execution order.

------------------------------------------------------------------------

# 6. Functional Requirements

## 6.1 Process Input

The system must allow users to input multiple processes with the
following attributes:

| Attribute \| Description \|

\|----------\|-------------\| Process ID \| Unique identifier \| \|
Arrival Time \| Time when process enters ready queue \| \| Burst Time \|
CPU execution time required \| \| Priority \| Priority level (if
applicable) \|

Example:

Process List

P1 Arrival:0 Burst:5 Priority:2\
P2 Arrival:1 Burst:3 Priority:1\
P3 Arrival:2 Burst:8 Priority:3

------------------------------------------------------------------------

## 6.2 Scheduling Algorithms

The simulator must support the following algorithms:

### First Come First Serve (FCFS)

Processes are executed in the order they arrive.

### Shortest Job First (SJF)

The process with the smallest burst time is scheduled next.

Variants: - Non-preemptive SJF - Preemptive SJF (Shortest Remaining Time
First)

### Round Robin (RR)

Processes execute in a circular queue with a fixed time quantum.

### Priority Scheduling

Processes with higher priority execute first.

Variants: - Preemptive - Non-preemptive

------------------------------------------------------------------------

# 7. Simulation Features

The system must:

-   Simulate CPU execution step-by-step
-   Maintain a ready queue
-   Update process states dynamically

Process states include:

-   Ready
-   Running
-   Waiting
-   Completed

------------------------------------------------------------------------

# 8. Output Requirements

The simulator must display:

## Process Table

Example:

  Process   Arrival   Burst   Waiting   Turnaround
  --------- --------- ------- --------- ------------
  P1        0         5       3         8
  P2        1         3       1         4
  P3        2         8       6         14

------------------------------------------------------------------------

## Gantt Chart

Example:

    0   P1   5   P2   8   P3   16

------------------------------------------------------------------------

## Performance Metrics

The simulator must compute:

-   Average Waiting Time
-   Average Turnaround Time
-   Average Response Time
-   CPU Utilization
-   Throughput

------------------------------------------------------------------------

# 9. Non‑Functional Requirements

## Performance

The system should handle at least 100 simulated processes efficiently.

## Usability

The interface should be simple and readable via terminal output.

## Reliability

The program should handle invalid inputs gracefully.

## Portability

The system must compile and run on standard Linux distributions.

------------------------------------------------------------------------

# 10. Tools and Technologies

  Category               Tool
  ---------------------- ---------
  Programming Language   C / C++
  Compiler               GCC
  Build Tool             Make
  Version Control        Git
  Platform               Linux

------------------------------------------------------------------------

# 11. Suggested Folder Structure

    cpu-scheduling-simulator
    │
    ├── src
    │   ├── main.c
    │   ├── scheduler.c
    │   ├── algorithms.c
    │   └── metrics.c
    │
    ├── include
    │   ├── scheduler.h
    │   └── process.h
    │
    ├── data
    │   └── sample_input.txt
    │
    ├── docs
    │   └── project_specification.md
    │
    ├── Makefile
    └── README.md

------------------------------------------------------------------------

# 12. Data Structures

Example Process Structure:

    struct Process {
        int pid;
        int arrival_time;
        int burst_time;
        int remaining_time;
        int priority;
        int waiting_time;
        int turnaround_time;
    };

Other required structures:

-   Ready Queue
-   Process Table
-   Timeline Array

------------------------------------------------------------------------

# 13. Development Workflow

Step 1 --- Project Setup\
Initialize repository and folder structure.

Step 2 --- Process Input System\
Implement process input and validation.

Step 3 --- FCFS Algorithm\
Implement the simplest scheduling algorithm first.

Step 4 --- Add Additional Algorithms\
Implement SJF, Priority, and Round Robin.

Step 5 --- Metrics Calculation\
Compute waiting time and turnaround time.

Step 6 --- Gantt Chart Generator\
Visualize execution order.

Step 7 --- Testing\
Run simulations with different datasets.

------------------------------------------------------------------------

# 14. Testing Strategy

Test cases should include:

-   Single process
-   Multiple processes with same arrival time
-   High CPU burst processes
-   Different time quantum values
-   Edge cases with zero burst time

------------------------------------------------------------------------

# 15. Future Improvements

Possible extensions include:

-   GUI visualization
-   Real-time animation of scheduling
-   Multi-core CPU simulation
-   Integration with Linux process monitoring

------------------------------------------------------------------------

# 16. Evaluation Criteria

Typical evaluation metrics for the project:

| Criteria \| Weight \|

\|--------\|--------\| Algorithm Correctness \| 40% \| \| Code Structure
\| 20% \| \| Documentation \| 20% \| \| Output Visualization \| 10% \|
\| Testing \| 10% \|

------------------------------------------------------------------------

# 17. Conclusion

The CPU Scheduling Simulator provides a practical way to understand how
operating systems manage process execution. By implementing classical
scheduling algorithms and analyzing their performance, students gain
hands-on experience with one of the most critical responsibilities of an
operating system.

This project strengthens understanding of scheduling theory while also
building practical programming skills in Linux system environments.
