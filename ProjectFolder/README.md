# System Call Tracing for xv6

## Project Summary

This project adds a small system call tracer to xv6-public. Tracing is off when xv6 boots. A new `trace` syscall controls a kernel flag:

- `trace(1)` turns tracing on
- `trace(0)` turns tracing off
- `trace(-1)` returns the current state

When tracing is on, the syscall dispatcher prints each valid syscall before it runs. The trace syscall does not trace itself.

Trace line format:

```text
trace: pid=4 proc=tracetest syscall=16 name=write
```

The PID can change between runs.

## Team

- Dillen Risher: documentation and design
- Malachai Pruitt: implementation and testing

## Modified Files

- `xv6_public/syscall.h`: adds `SYS_trace`
- `xv6_public/syscall.c`: stores trace state, maps syscall numbers to names, prints trace lines in the dispatcher
- `xv6_public/sysproc.c`: implements `sys_trace`
- `xv6_public/defs.h`: declares `syscall_trace_set`
- `xv6_public/user.h`: declares the user `trace` call
- `xv6_public/usys.S`: adds the user syscall stub
- `xv6_public/Makefile`: builds `trace`, `strace`, and `tracetest`; adjusts flags for the current toolchain
- `xv6_public/kernel.ld`: keeps xv6 linker symbols while avoiding oversized kernel images on newer binutils
- `xv6_public/user.ld`: keeps user program ELF files in the layout expected by xv6 `exec`
- `xv6_public/trace.c`: command to turn tracing on, turn it off, or print status
- `xv6_public/strace.c`: runs another command while tracing is enabled
- `xv6_public/tracetest.c`: exercises common syscalls

## Build

Run these commands from `ProjectFolder/xv6_public`:

```text
make clean
make
```

Expected build artifacts include:

```text
kernel
xv6.img
fs.img
bootblock
_trace
_strace
_tracetest
```

## Run

Run xv6 with QEMU:

```text
make QEMU=qemu-system-i386 qemu-nox
```

The shell prompt is:

```text
$
```

Exit QEMU from `qemu-nox` with:

```text
Ctrl-a x
```

## Test Commands

Run these inside xv6:

```text
trace status
tracetest
trace on
tracetest
trace off
strace tracetest
strace ls
```

Expected behavior:

- `trace status` prints `trace off` after boot.
- `tracetest` runs without trace lines while tracing is off.
- `trace on` enables tracing.
- `tracetest` prints trace lines while tracing is on.
- `trace off` disables tracing.
- `strace tracetest` traces `tracetest` while it runs.
- `strace ls` traces `ls` while it runs.

Example trace lines:

```text
trace: pid=4 proc=tracetest syscall=16 name=write
trace: pid=4 proc=tracetest syscall=11 name=getpid
trace: pid=4 proc=tracetest syscall=14 name=uptime
trace: pid=4 proc=tracetest syscall=13 name=sleep
trace: pid=4 proc=tracetest syscall=1 name=fork
trace: pid=4 proc=tracetest syscall=3 name=wait
```

## Known Limitations

- Tracing is a single kernel-wide flag, not a per-process setting.
- Trace output goes to the xv6 console and can mix with normal program output.
- `strace` traces the parent `strace` process during `fork` and `wait` because tracing is enabled before the child is created.
- Only existing xv6 syscalls are named.
