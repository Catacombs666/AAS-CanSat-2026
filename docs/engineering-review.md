# Engineering design review

This retrospective is derived from Team 1118's PDR and CDR. CDR selections take precedence when they differ; surviving firmware is treated as a separate historical snapshot. Page references are printed PDF page numbers.

## Mission architecture

PDR pp. 6–8 and CDR pp. 6–13 describe the competition objectives: launch as an integrated container/payload, initial parachute descent, autonomous transition to a steerable paraglider, navigation toward a target GPS coordinate, protected egg delivery near the ground and two-camera recording. The system was intended to provide continuous sensor reporting at 1 Hz. These are mission objectives, not evidence of successful flight.

## Mechanical subsystem

CDR pp. 35–52 document container and nosecone, electronics bay, mounting, descent-control concept, and egg protection. PETG CF was selected for structural parts; TPU for the flexible egg protector. The container was described with a 2 mm wall. CAD and printed-part photos appear on pp. 39–41. The CDR reported no major change since PDR apart from dimensional strengthening.

CDR p. 56 reports structure 561.2 g, electronics 246.3 g, other components 131 g, total 938.5 ± 8.9 g and payload 563.5 ± 7.2 g. With 50 g contingency the central estimate becomes 988.5 g, below the 990 g lower bound of the nominal requirement; actual compliance cannot be inferred without the final weighed assembly. The CDR test table calls mass/dimension compliance verified, but no independent measurement log survives.

## Electrical and data handling

CDR pp. 16–26, 58–80: Teensy 4.1, BMP390, ICM-20948, u-blox M10, INA226, XBee PRO S3B, microSD and two SQ11 cameras. Power source is a nominal 7.4 V, 4.5 Ah 2S pack (33.30 Wh); regulated 5 V and 3.3 V domains were planned. Separate camera/recovery power is documented. The CDR estimates 2.257 Wh over two hours, leaving 31.043 Wh nominal; these calculations are not a measured runtime or safety validation. Some component-current units in the original budget are inconsistent and should be audited.

CDR pp. 7, 17, 76: INA226 replaces Teensy analog estimates, BMP390 is selected as a release-altitude sensor, SY8205 replaces the earlier regulator, and OJ-A128NK-03 is selected for ground antenna. The surviving wiring illustration is an earlier conceptual illustration with differing components, not a verified schematic.

## Software and communications

CDR pp. 83–91 describe the flight state machine and development progress. The original HTML state diagram and original sketches are archived. The architecture involves sensing, state management, telemetry and logging. CDR pp. 93–104 describe a laptop ground station with XBee USB interface, directional antenna, Python, pyserial, CSV, Chart.js, Leaflet and Three.js. Original application source was lost; CDR screenshots are historical evidence, not the reconstructed interface.

## Recovered code versus CDR

| Topic | CDR | Surviving sketch |
|---|---|---|
| Power sensor | INA226 | Analog ADC and placeholder scales |
| Telemetry | p. 70: 26 fields; p. 103: 21 fields | 22 fields plus optional event data |
| Navigation | Autonomous target steering objective | No complete GPS steering algorithm evident |
| Reset continuity | Required | Persistent recovery not demonstrated |
| Flight control safety | Near-ground instrument delivery objective | Release logic mismatch and no validated timeout; not safe for hardware |
| Simulation | Preflight validation | Not isolated from physical outputs |

Do not use the source for actual flight or actuators. No compile or hardware validation has been performed on the archived code.

## Cost and schedule

CDR p. 142: electronics $433.23, mechanics $189.11, total $622.34 (design estimate, not an audited spend). The CDR conclusion (p. 148) reports first printed prototypes, ordered electronics, completed major software development and incomplete integration, descent and environmental testing. See [verification](verification.md).