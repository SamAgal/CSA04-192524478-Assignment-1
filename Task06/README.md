# Task 6 – Process control

- **fork()** creates a child copy of the caller; it returns 0 in the child and the child's ID in the parent.
- **exec()** replaces the process image with a new program, keeping the process ID.
- **wait()/waitpid()** blocks the parent until a child changes state and collects its status.
- **exit()** ends the process and leaves the status for the parent.

A shell reads a line, forks, the child execs the command, and the shell waits and reads the status with WIFEXITED and WEXITSTATUS (shown as $?). Keeping fork and exec separate lets the child change redirections, pipes or privileges before the new program starts.

~~~
Job A: shell -fork-> child -exec "true"------> exit 0  -> waitpid: status 0
Job B: shell -fork-> child -exec sh -c exit 7> exit 7  -> waitpid: status 7
Job C: shell -fork-> child -raise(SIGKILL)---> killed  -> waitpid: signal 9
~~~

**Output:** `job A: exited with status 0`, `job B: exited with status 7`, `job C: killed by signal 9`.

**Why fflush(stdout) before fork().** Unflushed text sits in a user-space buffer that fork copies; parent and child could then both print it.

**Zombies (measured, Task06/zombie_ps.txt):**

~~~
  PID  PPID STAT CMD
  749   732 S    ./zombie
  751   749 Z    [true] <defunct>
  752   749 Z    [sh] <defunct>
  753   749 Z    [zombie] <defunct>
~~~

A zombie holds only its process-table entry: PID, exit status and resource usage. The parent removes it by calling wait. If the parent dies, the orphaned child is adopted by init (or a subreaper), which waits for it. An orphan is a running child whose parent has ended.

## Alternative: posix_spawn or threads

| Method (1,000 runs) | Time each | 1,000 total | Memory | Isolation |
|---|---|---|---|---|
| fork + exec | 630 µs | 0.63 s | Copy-on-write, then replaced | Separate processes |
| posix_spawn | 594 µs | 0.59 s | Can avoid copying page tables | Separate processes |
| Threads | 5.7 µs | 0.006 s | Whole address space shared | None: one crash kills all |

The thread test loads no program, so it is not a like-for-like command run. fork costs O(p) in the parent's mapped pages for page tables; copy-on-write copies a page only when written. posix_spawn is chosen for large parents, fork + exec where setup is needed, and threads are not used for operator commands.

