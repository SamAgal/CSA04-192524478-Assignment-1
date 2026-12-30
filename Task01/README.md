# Task 1 – Requirements of each environment

Requirements are ranked by the harm caused when they are missed: injury first, then loss of service, data or money, then inconvenience.

| Environment | 1st | 2nd | 3rd | Justification |
|---|---|---|---|---|
| Train-control unit | Response (brake within 5 ms) | Reliability | Security | A late brake can kill; a crashed or hijacked unit cannot brake correctly. Throughput matters little. |
| Platform display | Reliability | Freshness (about 1 s) | Security | Wrong or blank information misleads crowds; a defaced screen could cause panic. |
| Ticket kiosk | Security | Reliability | Response (under 1 s) | It handles card data; then it must sell tickets; touch delay is only annoying. |
| Staff handheld | Battery (10 h) | Security | Response | A dead device cuts staff off. A 15 Wh battery (assumed) allows 1.5 W on average. |
| Control-room server | Availability | Integrity and security | Throughput | It must never stop; corrupt train positions or fares are serious. |
| CCTV server | Throughput (300 MB/s) | Storage reliability | Security and privacy | 600 streams must be processed without loss. |
| Inter-line link | Security | Reliability | Latency | It is the door to outside networks. |

**Conflicts.** A guaranteed deadline conflicts with many background services. Availability conflicts with restarting for updates (solved by rolling updates on a cluster). Battery life conflicts with constant polling and a bright screen. Strong encryption and logging conflict with low latency and power.

**Safety-critical.** Brake response, reliability and integrity of the train unit; integrity and availability of train positions on the server; accurate emergency messages on displays.

**Lessons from history.**

- Batch systems: run fare reconciliation and video re-indexing overnight.
- Multiprogramming and time-sharing: keep the server CPU busy and share it between operators, but time-sharing gives fair rather than guaranteed response, so it does not suit braking.
- Personal computers: a friendly interface suits kiosks, but their open, many-service design increases attack surface.
- Mobile systems: sleep states, app sandboxing and push messages suit handhelds.
- Distributed systems: several lines need replication and must expect network failure.

## Alternative: one desktop OS everywhere

| Measure | Fit-for-purpose plan | One desktop OS |
|---|---|---|
| Worst-case brake response | Bounded and analysable (RTOS) | No guaranteed bound |
| Memory per small device | KB to a few GB | e.g. Windows 11 minimum: 4 GB RAM, 64 GB storage |
| Administration | Several platforms, small images | One skill set, but every device gets desktop-sized patches |

Patching effort is O(d × u) for d devices and u updates in both cases; the desktop plan has a larger u and larger downloads. Memory is O(d × image size). The single OS is simpler to learn but fails the most important requirement, so it is rejected.

