# Task 5 – System calls

| Category | Linux examples |
|---|---|
| Process control | fork, execve, waitpid, exit_group |
| File management | openat, read, write, close |
| Device management | ioctl, mmap |
| Information maintenance | getpid, clock_gettime |
| Communication | pipe, socket, sendto, recvfrom |
| Protection | chmod, setuid, umask |

**What happens in read(fd, buf, n) on x86-64:**

~~~
program -> read() wrapper in libc
        -> puts call number 0 in rax; fd, buf, n in rdi, rsi, rdx
        -> "syscall" instruction (trap): CPU enters kernel mode
        -> kernel entry saves state, looks up the system-call table
        -> checks fd and that buf is a valid user address
        -> data in page cache? copy to buf : start disk I/O and sleep
        -> result placed in rax; return to user mode
        -> wrapper returns n, or -1 and sets errno
~~~

**Parameter passing.** Registers are fastest (Linux uses up to six). Larger data is placed in a memory block and its address passed in a register. Some architectures push parameters on the stack for the kernel to copy.

**strace** records every system call, its arguments and result. **-c** summarises counts; **-e trace=** filters.

**Code result:** `lines 5, bytes 69, read() calls 3` (matches the expected output). The only change outside TODO 1 is an optional BUFSZ macro used to test other sizes.

~~~
openat(AT_FDCWD, "events.log", O_RDONLY) = 3
read(3, "train 12 arrived\nplatform 2 clea"..., 64) = 64
read(3, "ault\n", 64)                   = 5
read(3, "", 64)                         = 0
~~~

strace -c reported **5** reads, not 3: the other two are the dynamic loader reading shared-library headers (one library is specific to the test machine, so another PC will normally show 4).

| Buffer (bytes) | 8 | 64 | 4096 |
|---|---|---|---|
| read() calls by program | 10 | 3 | 2 |

The count is ceil(n / b) + 1.

## Alternative: fopen and fgets

For a 1 MiB file, fgets made 259 read() calls in total (257 for the file, 2 by the loader). Raw read() made 16,387 with a 64-byte buffer. System calls are O(n / 4096) against O(n / b). Time is O(n) for both, but the library has a much smaller constant for system calls. Extra space is one stdio buffer, typically 4 KB, plus the line buffer: O(1).

