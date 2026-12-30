# CSA04 Operating Systems – Assignment 1 (CO1)

- Name: ____________________
- Register number: 192524478
- Repository: https://github.com/SamAgal/CSA04-192524478-Assignment-1
- Compiler: gcc 13.3.0
- Distribution: Ubuntu 24.04.5 LTS (kernel 6.18.44, virtual machine, 1 CPU)
- Compile command: `gcc -std=c11 -Wall -Wextra file.c -o file` (add `-pthread` for spawn_bench.c, `-O2` for Task03, Task08, Task10)

## How to run
    sudo apt install gcc strace time python3
    sh run_all.sh
Each script compiles its programs and rewrites the output files next to them. Timings will differ between machines.

## Results
| Task | Result |
|---|---|
| 1, 2 | Requirements ranked; an OS type chosen per environment |
| 3 | System call 0.07 us, message round trip 1.51 us |
| 4 | Service table per environment |
| 5 | lines 5, bytes 69, read() calls 3 |
| 6 | Jobs: status 0, status 7, signal 9; zombies observed |
| 7 | dmesg captured; systemd-analyze unavailable on the test VM |
| 8 | cli, hlt and kernel write blocked in user mode |
| 9 | 110.800, 4.978, 2.090 ns |
| 10 | strace, time, fork and vDSO measurements |
| 11, 12 | Recommended plan; modified design for driverless and cloud |

Full report: `report/`.
