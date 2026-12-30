# Task 9 – Memory hierarchy and I/O

| Level | Typical access | Typical size |
|---|---|---|
| Registers | under 1 ns | about 1 KB |
| Cache | 1–40 ns | KB to tens of MB |
| Main memory | about 100 ns | GB |
| SSD | about 100 µs | hundreds of GB to TB |
| Hard disk | 5–10 ms | TB |
| Network storage | ms or more | TB to PB |

| Data | Placement | I/O method |
|---|---|---|
| Brake-sensor readings | Registers and locked RAM; log to flash later | Interrupt |
| Timetable | RAM cache over replicated SSD database | DMA |
| Smart-card transactions | Durable SSD journal, replicated | Interrupt and DMA |
| CCTV recordings | RAM buffer, then disk array; archive to network storage | DMA |
| Slow simple devices (LED) | Device register | Programmed I/O |

At 300 MB/s, one line produces 25.9 TB a day, or 778 TB for 30 days (retention period assumed).

**Code result:** A 110.800 ns, B 4.978 ns, C 2.090 ns (matches). In case A the parts are cache 0.9 ns, memory 9.9 ns and SSD 100 ns, so the **SSD** dominates although only 0.1% of accesses reach it.

Taking "1%" as one percentage point, in case A raising the cache hit ratio from 90% to 91% saves 10.98 ns; raising the memory hit ratio from 99.0% to 99.1% saves 9.99 ns. The cache gain is slightly larger. In case B they are almost equal (1.989 and 1.998 ns), and in case C the cache gain is larger (1.090 and 0.100 ns, since memory can only rise from 99.99% to 100%). Caching therefore makes timetable look-ups far faster.

## Alternative: interrupt per 4-byte word instead of DMA

| 2 GiB recording | Interrupt per word | DMA (1 MiB blocks) |
|---|---|---|
| Interrupts | 536,870,912 | 2,048 |
| CPU time at 2 µs each | 1,073.7 s (17.9 min) | 4.1 ms |
| Memory buffers | Small device buffer plus RAM buffer | Pinned RAM block(s), e.g. two 1 MiB |

CPU work is O(n / 4) against O(n / block). For 600 cameras, word interrupts would need 150 CPU-seconds every second, which is not practical. DMA is chosen. These figures are calculated, not measured.

