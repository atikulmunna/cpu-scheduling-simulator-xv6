#!/usr/bin/env bash
set -euo pipefail

XV6_DIR="${XV6_DIR:-/tmp/xv6-riscv}"
TITLE="xv6 OS - CPU Scheduling Demo"
export XV6_DIR TITLE

if [ ! -d "$XV6_DIR" ]; then
  echo "xv6 directory not found: $XV6_DIR"
  echo "Set XV6_DIR=/path/to/xv6-riscv or run the xv6 setup first."
  exit 1
fi

runner='
set -u
cd "$XV6_DIR"
printf "\033]0;%s\007" "$TITLE"
clear
echo "============================================================"
echo "  xv6 OS - CPU Scheduling Simulator"
echo "============================================================"
echo
echo "This is a separate QEMU terminal running xv6."
echo
echo "After the xv6 shell prompt appears, type:"
echo "  cpusched"
echo
echo "Suggested demo inputs:"
echo "  1   load sample data"
echo "  9   run all and compare"
echo "  2   Round Robin quantum for option 9"
echo "  0   exit cpusched"
echo
echo "To quit QEMU/xv6: press Ctrl-a, then x"
echo "============================================================"
echo
make qemu
status=$?
echo
echo "QEMU exited with status $status."
echo "Press Enter to close this window."
read _
'

if command -v ptyxis >/dev/null 2>&1; then
  ptyxis --title "$TITLE" -- bash -lc "$runner"
elif command -v gnome-terminal >/dev/null 2>&1; then
  gnome-terminal --title "$TITLE" -- bash -lc "$runner"
elif command -v konsole >/dev/null 2>&1; then
  konsole --new-tab --workdir "$XV6_DIR" -p tabtitle="$TITLE" -e bash -lc "$runner"
elif command -v xfce4-terminal >/dev/null 2>&1; then
  xfce4-terminal --title "$TITLE" --command "bash -lc '$runner'"
elif command -v xterm >/dev/null 2>&1; then
  xterm -T "$TITLE" -e bash -lc "$runner"
else
  echo "No supported terminal emulator found."
  echo "Run manually:"
  echo "  cd $XV6_DIR && make qemu"
  exit 1
fi
