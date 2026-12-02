# Verification and evidence

CDR pp. 113–116 report the following statuses. “Verified” below reproduces the team's CDR assessment, not independent verification or a new test result.

| Test area | CDR status |
|---|---|
| Structural shock and vibration | Active |
| Parachute / paraglider descent | Active |
| Egg release and protection | Active |
| Mass and dimensions | Verified |
| IMU initialization | Verified |
| Temperature, pressure and voltage | Verified |
| Camera recording | Verified |
| GPS decoding | Active |
| Battery current measurement | Verified |
| Deployment camera capture | Verified |
| Voltage regulator | Verified |
| Battery duration | Active |
| Telemetry rate | Active |
| Mechanism actuation | Active |
| Independent beacon | Verified |
| Radio range and network configuration | Active |
| Flight-state transitions | Active |
| Simulation mode / commands | Active |
| Processor reset recovery | Verified |
| Ground station display | Verified |
| Time sync / calibration | Active |

The CDR conclusion lists integration, additional subsystem tests, descent tests and environmental tests as remaining work. Final flight telemetry, photographs from the actual launch, final scores and independently measured performance are not available in this archive.

## Requirements traceability

- Mass: S1; 1000 ± 10 g.
- Structural: S8, S9; 30 G shock and 15 G vibration design requirements.
- Descent: C4 (15 ± 3 m/s), C6/C7 (5 ± 3 m/s).
- Telemetry: C9 / X4; 1 Hz.
- Ground control: G1–G8; calibration, CSV, time and display.
- Cost: C14; under $1000 excluding ground equipment.

This is an abbreviated traceability index, not a replacement for the full CDR requirements matrix (pp. 125–136).

## Retrospective software tests

The browser replay and Python parser are reconstructed tools. Their sample inputs are synthetic and no hardware connection is used. They validate only display and parsing behavior, not payload functionality.