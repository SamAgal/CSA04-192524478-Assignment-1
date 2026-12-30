# Task 11 – Recommended plan

| Environment | OS type and structure | Services and protection | I/O method |
|---|---|---|---|
| Train unit | Certified hard RTOS, microkernel (e.g. QNX OS for Safety) | Minimal; memory protection, priority scheduling, watchdog, secure boot | Interrupt, DMA |
| Displays | Embedded Linux, modular | Read-only root, signed updates | DMA graphics |
| Kiosks | Hardened embedded Linux | Process isolation, MAC, encrypted payment reader, secure boot | Interrupt, DMA |
| Handhelds | Managed Android | Sandboxing, encryption, remote wipe, power management | Event driven |
| Control room | Linux cluster, two nodes plus witness | Access control, audit, replication, rolling updates | DMA |
| CCTV | SMP Linux | Restricted access, resource limits, RAID | DMA |
| Inter-line link | Hardened Linux gateway pair | Firewall, mutual TLS, minimal services | DMA networking |

**Limits and risks.** Several platforms need several skills; certification and licences cost money; a cluster can suffer common software faults; my measurements come from one virtual CPU; no target hardware was tested.

**Five lines.** The pattern holds if each line can run alone and shares passenger records through a replicated, partitioned service. A single central server would become a bottleneck and a shared point of failure. CCTV should be processed per line.

## Alternative: one RTOS family on all embedded devices

For 130 trains there are 260 cab units (two per train). One family gives one tool chain and update process, so effort falls, although each configuration is still tested: O(c) configurations, with deployment O(d) devices. The smallest device can use a kernel of only kilobytes to megabytes. The main risk is common-mode failure: one faulty shared update could disable trains, displays and kiosks together. Use signed, staged roll-outs with A/B partitions and roll-back. It is a reasonable option for trains and displays, but weaker for kiosks, which need a rich UI and payment software.

