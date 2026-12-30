# Task 4 – Operating-system services

Y = needed, L = limited, N = removed.

| Service | Train unit | Display | Kiosk | Handheld | Server | CCTV |
|---|---|---|---|---|---|---|
| User interface | L (driver panel) | L | Y | Y | Y | L |
| Program execution | L (fixed tasks) | L | L | Y | Y | Y |
| I/O operations | Y | Y | Y | Y | Y | Y |
| File system | L (event log) | L | Y | Y | Y | Y |
| Communication | Y | Y | Y | Y | Y | Y |
| Error detection | Y | Y | Y | Y | Y | Y |
| Resource allocation | Y (static) | L | Y | Y | Y | Y |
| Accounting | N | N | L (audit) | L | Y | L |
| Protection and security | Y | Y | Y | Y | Y | Y |

**Removed from the train unit:** general GUI, user accounts, accounting, shell, package manager, swapping, dynamic loading of unknown programs and unused network services. Watchdog, memory protection and secure boot stay.

**Essential on the server:** journaling file system, networking, multi-user access control, auditing and accounting, resource limits, error logging, clustering.

**Kiosk card data.** The payment program and the screen program are separate processes under separate users, each with its own virtual address space. The MMU makes any access to unmapped memory fault. File permissions, mandatory access control (SELinux or AppArmor) and system-call filtering (seccomp) restrict what a compromised program can do. Better still, a certified card reader encrypts card data so the kiosk never sees it in clear.

## Alternative: full desktop OS on kiosks

Extra services use RAM and disk (order of gigabytes instead of hundreds of megabytes, an estimate). Boot work grows roughly as O(s) for s services started one after another, so recovery after a power cut is slower. Expected security updates grow with the number of installed packages p, O(p), and each must be tested on 48 kiosks per line.

