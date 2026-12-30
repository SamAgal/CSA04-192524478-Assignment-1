# Task 2 – Type of operating system

| Environment | Chosen type | Rejected, with reason |
|---|---|---|
| Train-control unit | Hard real-time embedded | Soft RT and desktop: a missed deadline is not acceptable |
| Platform display | Embedded Linux (soft real-time is enough) | Hard RTOS: needless cost; desktop: unused services |
| Ticket kiosk | Hardened embedded Linux | Desktop: larger attack surface; bare RTOS: weak UI and payment support |
| Staff handheld | Handheld (managed Android) | Desktop: battery drain; RTOS: poor app support |
| Control-room server | Clustered server Linux with fail-over | Single mainframe or desktop: single point of failure |
| CCTV server | Multiprocessor (SMP) Linux | Mainframe: poor value for video; asymmetric MP: master becomes bottleneck |
| Inter-line link | Distributed system over hardened gateway OS | Shared memory or one central machine: lines must work independently |

**SMP versus asymmetric MP.** In SMP every processor runs the kernel and takes any camera stream, so load balances and one processor is not a single scheduler. In asymmetric MP a master assigns all work and limits scaling. SMP is chosen.

**Cluster.** An active and a standby node with replicated data, heartbeat and a virtual IP address. A third witness node gives a majority so that both nodes cannot act as primary (split brain). Updates are applied to the standby first.

## Alternative: one mainframe-class machine

Assume one server is 99.5% available. One machine is then down about 43.8 hours a year. Two independent servers give 1 − 0.005² = 99.9975%, about 13 minutes, before adding fail-over time and common faults. A real mainframe is far more reliable than 99.5%, but it is still one site and one system image. It also costs more up front.

Throughput does not grow linearly. By Amdahl's law with 95% parallel work, speed-up is 5.9 on 8 processors, 12.6 on 32 and 15.4 on 64. Memory in one machine is bounded by its slots (shared space); a cluster adds memory with each node but keeps replicated copies, O(k × data) for k replicas.

