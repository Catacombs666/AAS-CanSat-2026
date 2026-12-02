<div align="center">

<img src="docs/assets/banner.svg" alt="Bumble Bee CanSat 2026 — Team 1118" width="100%">

# Bumble Bee | AAS CanSat 2026

**International launch finalist · Team 1118 · Kazakhstan**

[Interactive portfolio (after Pages activation)](https://catacombs666.github.io/AAS-CanSat-2026/) · [System design](docs/engineering-review.md) · [Flight software](firmware/) · [Test evidence](docs/verification.md)

</div>

## Mission and achievement

Bumble Bee was selected as one of the **41 teams invited to the launch finals** of the American Astronautical Society Student CanSat Competition, scheduled for June 4–7, 2026, in Staunton, Virginia. The official invitation is dated March 18, 2026. [Read the official invitation](docs/reviews/AAS-invitation-Team-1118.pdf). Qualification is documented; a completed competition flight or final placing is not claimed.

Our project was a student-designed autonomous CanSat payload with a protective mechanical enclosure, controlled paraglider descent, GPS navigation objective, fragile instrument delivery, onboard sensing, radio telemetry and ground control. The design progressed through a 137-page Preliminary Design Review (PDR) and a 148-page Critical Design Review (CDR).

## Project at a glance

| Design requirement / estimate | Value |
|---|---:|
| Combined mass requirement | 1,000 ± 10 g |
| Initial parachute descent target | 15 ± 3 m/s |
| Paraglider descent target | 5 ± 3 m/s |
| Telemetry target | 1 Hz |
| CDR estimated hardware cost | $622.34 |
| CDR nominal battery energy | 33.30 Wh |
| CDR estimated mass, before contingency | 938.5 ± 8.9 g |

These are requirements or design-review estimates, not measured flight results.

## System architecture

```mermaid
flowchart LR
  S[Pressure / IMU / GNSS / power sensing] --> MCU[Teensy 4.1 flight computer]
  MCU --> LOG[MicroSD logging]
  MCU <--> RF[XBee PRO S3B]
  RF <--> GCS[Ground control station]
  MCU --> M[Payload mechanisms]
  P[Battery and regulated supply] --> MCU
  P --> S
  C[Independent cameras] --> V[Video recordings]
  B[Independent recovery beacon]
```

The flight computer coordinates sensing, state estimation, logging and communication. The mechanical concept uses a carbon-fiber-reinforced PETG enclosure and a flexible TPU instrument protector. The CDR selected BMP390, ICM-20948, u-blox M10, INA226, Teensy 4.1 and XBee PRO S3B; the recovered code is an earlier or incomplete snapshot with differences documented below.

## Prototype and design evidence

<table>
<tr><td align="center"><a href="docs/assets/prototype-assembled.jpg"><img src="docs/assets/prototype-assembled.jpg" width="250" alt="Original assembled prototype"></a><br>Assembled prototype</td><td align="center"><a href="docs/assets/cdr-12-layout.jpg"><img src="docs/assets/cdr-12-layout.jpg" width="350" alt="Original CDR CAD layout"></a><br>CDR p. 12 — CAD layout</td></tr>
<tr><td align="center"><a href="docs/assets/cdr-101-gcs.jpg"><img src="docs/assets/cdr-101-gcs.jpg" width="350" alt="Historical ground station"></a><br>CDR p. 101 — ground station</td><td align="center"><a href="docs/assets/cdr-39-nosecone.jpg"><img src="docs/assets/cdr-39-nosecone.jpg" width="350" alt="CAD and prototype comparison"></a><br>CDR p. 39 — nosecone</td></tr>
</table>

[Original visual archive](docs/assets/) · [Fusion 360 body file](mechanical/cad/bumble-bee-basic-body.f3d) · [Original state-machine diagram](docs/assets/original-flight-flowchart.jpg) · [CFD presentation evidence](docs/assets/cdr-40-cfd.jpg)

## Leadership and team

**Majhabul Hoque Tahsim — Team Leader.** The PDR identifies mechanical lead, electrical lead and software-team responsibilities. The review presentations attribute systems overview, sensor design, mechanical design, flight software collaboration and requirements compliance to him; the CDR also identifies management involvement. This is a team engineering project, not a solo build.

| Contributor | Documented role |
|---|---|
| Majhabul Hoque Tahsim | Team lead; mechanical/electrical lead in PDR, software contributor |
| Md Saifullah Mansur | Communications and software lead |
| Assylbek Guldana | Mechanical team; integration and testing |
| Yartay Maman | Mechanical team; descent control |
| Md Tanver Hossen | Electrical team; EPS and ground station |
| Amdad Ullah | Management; electrical/sensor team in CDR |
| Prof. Svetlana Peshaya | Faculty advisor |

## Explore the archive

| Location | Contents |
|---|---|
| [docs/](docs/) | Design synthesis, requirements, verification, source index and website |
| [firmware/](firmware/) | Recovered main Arduino sketch and seven separate component sketches |
| [ground-station/](ground-station/) | Reconstructed offline telemetry parser and demo |
| [simulation/](simulation/) | Clearly labeled illustrative mission replay |
| [mechanical/](mechanical/) | Mechanical description and model provenance |
| [hardware/](hardware/) | Avionics and power design notes |

## Archive integrity

The original flight logs and complete ground station source were not recovered. The browser dashboard and synthetic example are **post-project reconstructions**, not original flight data. Original firmware is unvalidated and must not be used to operate hardware. See [known discrepancies](docs/engineering-review.md#recovered-code-versus-cdr) and [source index](docs/sources.md). All seven prototype photographs, 18 original CDR slide extracts, historical wiring/flowchart images, team logo, Fusion 360 body file and official invitation are committed. Complete original PDR/CDR PDFs are available in the separately prepared review-document ZIP, not yet committed because the large binary upload failed. Third-party files of uncertain provenance remain excluded.

## Deploy the website

In GitHub repository **Settings → Pages → Deploy from a branch**, select **main** and **/docs**, then save. The portfolio HTML has been committed, but Pages deployment must be enabled manually. The browser dashboard is a retrospective demonstration, not a flight control station.

## Rights

No open-source license has been granted. Rights remain with the relevant contributors and third-party owners. Do not assume permission to reuse or redistribute project materials. See [publication notes](docs/sources.md).
