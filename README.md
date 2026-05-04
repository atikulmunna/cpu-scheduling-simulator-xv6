# CPU Scheduling Simulator for xv6

This project demonstrates classical CPU scheduling algorithms as an
Operating Systems course project. It includes two runnable versions:

- `xv6/cpusched.c`: xv6-riscv user program for the final xv6 requirement
- `src/`: original Linux terminal version with colored output and file input

The recommended final demonstration is to run `cpusched` inside xv6 through
QEMU, making it explicit that the simulator is executing in a separate OS.

## Features

- First Come First Serve (FCFS)
- Shortest Job First (SJF) Non-Preemptive
- Shortest Remaining Time First (SRTF)
- Round Robin with configurable time quantum
- Priority Scheduling Non-Preemptive
- Priority Scheduling Preemptive
- Gantt chart output
- Per-process result table
- Average waiting, turnaround, and response time
- CPU utilization and throughput
- Run All and Compare mode
- Comparison summary and ASCII bar charts in xv6

Lower priority number means higher priority. For example, priority `1`
runs before priority `3`.

## Project Structure

```text
cpu-scheduling-simulator/
├── xv6/
│   └── cpusched.c                 # xv6-riscv user program
├── src/
│   ├── main.c                     # Linux CLI menu
│   ├── algorithms.c               # Scheduling algorithms
│   ├── scheduler.c                # Linux input/output helpers
│   └── metrics.c                  # Linux metrics
├── include/
│   ├── process.h
│   ├── scheduler.h
│   └── colors.h
├── data/
│   └── sample_input.txt           # Linux file-input sample
├── docs/
│   └── XV6_RUN_GUIDE.md
├── exports/
│   └── sbench6/
├── run_xv6_window.sh              # Launch xv6 in a separate terminal
├── Makefile                       # Linux version build
└── README.md
```

## Ubuntu Prerequisites

Install the tools needed to build and run xv6:

```bash
sudo apt-get update
sudo apt-get install -y \
  build-essential \
  git \
  gcc-riscv64-linux-gnu \
  binutils-riscv64-linux-gnu \
  qemu-system-riscv \
  gdb-multiarch
```

On some Ubuntu versions, `qemu-system-riscv` may not exist. Use this instead:

```bash
sudo apt-get install -y qemu-system-misc
```

Verify the important tools:

```bash
which riscv64-linux-gnu-gcc
which riscv64-linux-gnu-ld
which qemu-system-riscv64
```

Expected output should include paths under `/usr/bin/`.

## xv6 Setup

From the main project folder:

```bash
cd /path/to/cpu-scheduling-simulator
git clone https://github.com/mit-pdos/xv6-riscv.git
```

Copy the xv6 simulator into xv6:

```bash
cp xv6/cpusched.c xv6-riscv/user/cpusched.c
```

Open the xv6 Makefile:

```bash
nano xv6-riscv/Makefile
```

Find the `UPROGS` section and add:

```make
	$U/_cpusched\
```

Example:

```make
UPROGS=\
	$U/_cat\
	$U/_echo\
	$U/_forktest\
	$U/_grep\
	$U/_init\
	$U/_kill\
	$U/_ln\
	$U/_ls\
	$U/_mkdir\
	$U/_rm\
	$U/_sh\
	$U/_stressfs\
	$U/_usertests\
	$U/_grind\
	$U/_wc\
	$U/_zombie\
	$U/_cpusched\
```

This tells xv6 to build `user/cpusched.c` into `user/_cpusched` and include
it in `fs.img`, so it can be run from the xv6 shell as `cpusched`.

## Run In xv6

Build and boot xv6:

```bash
cd /path/to/cpu-scheduling-simulator/xv6-riscv
make qemu
```

When xv6 boots, you will see:

```text
$
```

At the xv6 shell prompt, run:

```text
cpusched
```

## Recommended Demo Flow

Inside xv6:

```text
$ cpusched
```

Then enter:

```text
1
9
2
0
```

Meaning:

- `1`: load built-in sample process data
- `9`: run all algorithms and compare
- `2`: Round Robin time quantum
- `0`: exit the simulator

The program will show:

- Loaded process list
- Gantt chart for each algorithm
- Process table for each algorithm
- Metrics for each algorithm
- Comparison summary
- Best average waiting, turnaround, and response time
- ASCII bar charts

## xv6 Menu

```text
1. Load sample data
2. Enter data manually
3. Run FCFS
4. Run SJF Non-Preemptive
5. Run SRTF
6. Run Round Robin
7. Run Priority Non-Preemptive
8. Run Priority Preemptive
9. Run All and Compare
0. Exit
```

After choosing `1` or `2`, the xv6 version immediately prints the loaded
process list.

## Separate xv6 Window

To make it clear that the program is running in a separate OS, use the
launcher script from the main project folder:

```bash
cd /path/to/cpu-scheduling-simulator
XV6_DIR=./xv6-riscv ./run_xv6_window.sh
```

This opens a separate terminal window titled:

```text
xv6 OS - CPU Scheduling Demo
```

Then run this inside the xv6 window:

```text
cpusched
```

To shut down xv6/QEMU:

```text
Ctrl-a
x
```

If QEMU gets stuck, close the window or run this from Linux:

```bash
pkill qemu-system-riscv64
```

## Updating cpusched.c In xv6

If `xv6/cpusched.c` changes, copy it into the xv6 tree again:

```bash
cp /path/to/cpu-scheduling-simulator/xv6/cpusched.c \
   /path/to/cpu-scheduling-simulator/xv6-riscv/user/cpusched.c
```

Then rebuild:

```bash
cd /path/to/cpu-scheduling-simulator/xv6-riscv
make clean
make qemu
```

## xv6 Limitations

The xv6 version is intentionally simpler than the Linux version:

- No ANSI colors
- No Unicode table borders
- No file-based input
- Smaller limits: `MAX_PROCESSES = 10`, `MAX_GANTT = 64`

These choices keep the program compatible with xv6's small user-space
environment and limited terminal.

## Linux Version

The original Linux terminal simulator is still available.

Build:

```bash
cd /path/to/cpu-scheduling-simulator
make
```

Run:

```bash
./scheduler
```

Linux-only features:

- Colored terminal output
- Unicode table borders
- Manual input
- File input from `data/sample_input.txt`
- SBench 6 ASCII export option

Linux file input:

```text
data/sample_input.txt
```

Input file format:

```text
<number_of_processes>
<pid> <arrival_time> <burst_time> <priority>
```

Example:

```text
5
1 0 5 2
2 1 3 1
3 2 8 3
4 3 6 4
5 4 4 2
```

Clean Linux build artifacts:

```bash
make clean
```

## Optional SBench 6 Export

This was added during an earlier SB6/SBench interpretation and is not
required for xv6. It remains as an optional Linux export feature.

Run the Linux simulator:

```bash
./scheduler
```

Load processes, choose option `10`, select an algorithm, and write a `.txt`
file. The generated file is tab-separated numeric data:

```text
time    cpu_pid    P1_active    P2_active ...
```

Import it in Spectrum Instrumentation SBench 6 using ASCII import, tab
delimiter, one time column, and analog data columns.

## Troubleshooting

If `make qemu` says it cannot find a RISC-V GCC/binutils:

```bash
sudo apt-get install -y gcc-riscv64-linux-gnu binutils-riscv64-linux-gnu
```

If `qemu-system-riscv64` is missing:

```bash
sudo apt-get install -y qemu-system-riscv
```

or:

```bash
sudo apt-get install -y qemu-system-misc
```

If `cpusched` says command not found inside xv6:

1. Confirm `user/cpusched.c` exists in the xv6 tree.
2. Confirm `$U/_cpusched\` is listed in `UPROGS`.
3. Rebuild with:

```bash
make clean
make qemu
```

If the separate-window script closes immediately, run manually:

```bash
cd /path/to/cpu-scheduling-simulator/xv6-riscv
make qemu
```

If the script cannot find xv6:

```bash
XV6_DIR=./xv6-riscv ./run_xv6_window.sh
```
