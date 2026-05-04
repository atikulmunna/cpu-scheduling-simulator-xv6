# Running The Scheduler In xv6

The normal Linux version in `src/` uses standard C library features that
are not available inside xv6 user space. Use the standalone xv6 port:

```text
xv6/cpusched.c
```

## 1. Copy The Program Into xv6

From this project directory, copy the xv6 user program into your
`xv6-riscv` source tree:

```bash
cp xv6/cpusched.c /path/to/xv6-riscv/user/cpusched.c
```

## 2. Register It In The xv6 Makefile

Open `/path/to/xv6-riscv/Makefile` and find `UPROGS`. Add this entry:

```make
	$U/_cpusched\
```

For example:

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

## 3. Build And Run xv6

Inside the xv6 source tree:

```bash
make qemu
```

At the xv6 shell prompt, run:

```text
cpusched
```

## 4. Demo Flow

Inside the program:

1. Choose `1` to load sample process data.
2. Choose one algorithm:
   - `3` FCFS
   - `4` SJF Non-Preemptive
   - `5` SRTF
   - `6` Round Robin
   - `7` Priority Non-Preemptive
   - `8` Priority Preemptive
3. For Round Robin, enter a time quantum such as `2`.

The program prints a simple Gantt chart, process table, and metrics using
only xv6-supported terminal output.

## Notes

- File loading is intentionally removed in the xv6 port because xv6 user
  programs have a much smaller runtime environment than Linux programs.
- ANSI colors and Unicode table borders are removed for xv6 compatibility.
- The Linux version remains available through `make && ./scheduler`.
