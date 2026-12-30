# Task 3 – Operating-system structures

| Structure | Reliability | Performance | Updating |
|---|---|---|---|
| Monolithic | A driver fault can crash all | Fast, direct calls | Rebuild and reboot |
| Layered | Easier to verify | Overhead across layers | Change one layer if interfaces hold |
| Microkernel | Best fault isolation | Message-passing cost | Restart or replace one server |
| Modular | Module still has full kernel rights | Near monolithic | Load modules at run time |
| Hybrid | Depends on what stays in kernel | Good | Moderate |

**Real systems.** Linux is monolithic with loadable modules. Windows is hybrid. Android is a Linux kernel with a hardware abstraction layer, native libraries, runtime and framework. QNX is a microkernel. FreeRTOS is a small real-time kernel library linked with the application; by default tasks share one address space unless memory protection is used, so it is not a microkernel like QNX.

**Choices.** Train-control unit: microkernel (QNX-class), because a faulty driver is contained and the trusted code is small. Control-room server: modular monolithic Linux, because of throughput, drivers and cluster tools; faults are covered by fail-over.

## Alternative: monolithic kernel on the train unit

Measured (Task03/ipc_cost.c): one system call 0.07 µs; a request and reply to a separate server process over pipes 1.51 µs, about 21 times more. Pipes are slower than a real microkernel's message passing, so this overstates the gap. Even so, 1.5 µs is about 0.03% of the 5 ms budget. Both are O(1) per request (O(m) for m bytes copied). A monolithic kernel holds drivers in kernel space, so the privileged footprint is larger and one bad driver pointer can halt braking. The speed gained is not worth that risk.

