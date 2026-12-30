# Task 8 – CPU states and protection

A mode bit separates **user mode** from **kernel mode**. Privileged instructions (disable interrupts, halt, change page tables, direct I/O) work only in kernel mode. An **interrupt** is an asynchronous signal from hardware; a **trap** is caused by the running instruction (system call or fault). The **timer interrupt** returns control to the scheduler so that no program keeps the CPU.

If any program could disable interrupts, the hazard interrupt would be missed; if it could halt the CPU, braking would stop. A hardware watchdog is a further safeguard.

**Measured (Task08/protect.c):** cli, hlt and a write to a kernel address from user mode were each stopped with signal 11. A child's write to a variable did not change the parent's copy.

**Base and limit.** An address is allowed only if base ≤ address < base + limit; only the kernel loads these registers. Paging does the same per page: a process sees only pages in its own page table, with read, write and execute bits.

## Alternative: polling every 5 ms

The worst delay before noticing is the full 5 ms plus processing, which already breaks the 5 ms deadline. An interrupt takes about 20 µs, leaving almost all of the budget. Polling wakes the CPU 200 times a second even when nothing happens: O(T / interval) work against O(number of events).

| Method (measured, one event) | Detection delay | CPU used in about 1 s |
|---|---|---|
| Busy polling | 0.107 ms | 1001 ms |
| Poll every 5 ms | 3.298 ms (worst case 5 ms) | 1.51 ms |
| Blocking, event driven | 0.129 ms | 0.02 ms |

This is a user-space illustration, not a measurement of hardware interrupt latency.

