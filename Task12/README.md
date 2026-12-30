# Task 12 – Day-4 design challenge

## A. Impact analysis

| Part | Effect |
|---|---|
| Train OS type | Now drives the train (GoA4): hard real-time plus redundancy, obstacle and door supervision, no driver as fallback |
| Services | Radio communication, health monitoring, safe stop, remote diagnosis added |
| Control room | Supervises unattended trains; availability matters more |
| Kiosks and mobile app | New internet-facing ticketing path |
| Passenger records | Move to public cloud shared with partners |
| Protection | Secure boot, authenticated radio, partitioning, tenant isolation, encryption, data-protection law |

## B. Evaluation of the original design

- **Response time:** adequate in principle if braking stays on board. A radio or cloud round trip must never be part of the 5 ms loop.
- **Reliability:** **not adequate.** One cab computer without a driver is a single point of failure.
- **Security:** **not adequate.** The radio link, mobile app and shared cloud add attack paths the first design did not cover.

## C. Decision: MODIFY, with redesign of the train unit and passenger-data platform

~~~
TRAIN:  redundant computers (e.g. 2-out-of-3 voting)
        [ certified hypervisor: space and time partitions ]
          | Safety: ATP, brake | Driving: ATO | Comms | Infotainment (Linux) |
        Radio loss or disagreement -> defined safe state (controlled stop)

GROUND: control-room cluster + backup site
        operational network --(one-way / tightly filtered gateway)--> cloud

CLOUD:  mobile app -> API gateway -> ticketing -> passenger records
        each partner line: own tenant, roles and keys -> analytics on
        pseudonymised data
~~~

Passenger records use a distributed design with idempotent transactions, so a repeated request does not charge twice. Kiosks and gates keep working offline and synchronise later. Under India's DPDP Act 2023 and Rules 2025, most substantive duties are phased to apply from May 2027, so consent, breach reporting, retention and safeguards should be designed in now.

## D. Defence and trade-offs

- A vendor states that QNX OS for Safety is pre-certified for rail to EN 50128 SIL 4; PikeOS is a partitioning alternative stated as certifiable to SIL 4. An OS certificate does **not** certify the train: the whole system still needs assessment.
- Partitioning stops infotainment from taking safety CPU time or memory. It adds cost and switching overhead, and the hypervisor becomes critical. Physically separate computers are safer still where budget allows.
- Redundancy raises cost, power and software complexity, and identical copies can share a bug.
- The cloud scales for five lines and ticket peaks, at the price of internet dependence, vendor lock-in and privacy risk. Safety control therefore stays on premises and on board.
- Evidence from this work: message passing costs about 1.5 µs (small against 5 ms) and polling at 5 ms cannot meet the deadline. Before service, worst-case timing, fail-over and radio loss must be tested on the real hardware.

