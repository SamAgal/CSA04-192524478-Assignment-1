# Task 7 – System programs, design and implementation

| Category | Examples |
|---|---|
| File management | cp, mv, ls |
| Status information | ps, top, df |
| File modification | vim, sed |
| Programming-language support | gcc, assembler, python |
| Program loading | ld, ld.so |
| Communications | ssh, scp |
| Background services | systemd, cron, logging daemon |

**Policy and mechanism.** Scheduling: the timer interrupt and context switch are the mechanism; "brake task has highest priority" is the policy. Memory: page tables and permission bits are the mechanism; "only the payment process may map card buffers" is the policy. Separating them lets policy change without rewriting the mechanism.

**Language.** Train unit: C (a restricted subset such as MISRA C) on a certified kernel, with a little assembly for boot and context switch. Rust improves memory safety and is promising where a qualified tool chain is available. Server: Linux is mainly C with growing Rust support; applications can use C++, Rust or managed languages.

**Boot sequence:**

~~~
Power on -> Firmware (BIOS/UEFI: self-test, find boot device)
         -> Boot loader (GRUB: load kernel and initramfs)
         -> Kernel (set up memory, interrupts, drivers, mount root)
         -> First process, PID 1 (systemd)
         -> Services -> login / application
~~~

A loadable module (insmod/modprobe) is linked into the running kernel, its init function registers a driver or feature, and rmmod runs its exit function. It runs in kernel mode. A sample is in Task07/module; it has **not** been built or loaded here.

**Checked on the test machine:** dmesg showed the kernel version, command line and memory map (Task07/boot_output.txt). systemd-analyze **could not run** because this virtual machine does not use systemd; it must be run on a normal Linux PC with Task07/boot_check.sh.

## Alternative: whole kernel in assembly

Hand-written routines can be a little faster and smaller, but a modern compiler is usually close, and algorithmic complexity (Big-O) does not change. Portability is lost: each new processor needs a rewrite, O(code size) effort. Reviews, testing and certification become much harder. Assembly is kept only where C cannot express the operation.

