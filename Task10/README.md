# Task 10 – Measurement and comparison

**read() calls counted by strace -c (includes 2 loader reads):**

| File size (bytes) | b = 8 | b = 64 | b = 4096 |
|---|---|---|---|
| 69 | 12 | 5 | 4 |
| 4,096 | 515 | 67 | 4 |
| 65,536 | 8,195 | 1,027 | 19 |
| 1,048,576 | 131,075 | 16,387 | 259 |

These equal ceil(n / b) + 3, as expected.

**time command, 1,000,000 iterations, three runs:**

| Loop | real | user | sys |
|---|---|---|---|
| getpid system call | 0.06 s | 0.01–0.04 s | 0.01–0.04 s |
| ordinary function | below 0.01 s | below 0.01 s | below 0.01 s |

The user/sys split varies between runs because the runs are too short for precise accounting.

**1,000 fork + wait:** 33.8, 33.0, 32.5 ms (about 33 µs each).

**Against earlier judgements.** System calls cost far more than function calls, so buffering matters (supports Task 5). Loading a program (630 µs) costs much more than fork alone (33 µs; different test programs, so the comparison is approximate). Message passing is about 21 times a system call but tiny against 5 ms (supports the microkernel). Blocking used almost no CPU (supports interrupts and battery saving). None of this proves a worst case: that needs analysis and testing on the target RTOS.

## Alternative: getpid() through the vDSO

| Call | Time | Enters kernel? |
|---|---|---|
| getpid, real system call | 67.2 ns | Yes |
| clock_gettime, forced system call | 104.4 ns | Yes |
| clock_gettime, vDSO | 21.2 ns | No |

If getpid were answered in user space, its cost would likely be a few to tens of ns with no mode switches (an expectation; Linux does **not** provide getpid in the vDSO). The vDSO suits read-only data the kernel can publish, such as time and CPU number. It cannot serve calls that change kernel state or need permission checks, such as read, write, open and fork. Both are O(1); only the constant differs.

