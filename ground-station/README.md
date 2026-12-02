# Ground station (reconstructed offline viewer)

The original GCS used a laptop, XBee radio/USB adapter and Python-based application with plotting, maps and CSV logging (CDR pp. 93–104). Screenshots survive in the CDR; original app code was lost.

The new browser viewer (docs/index.html) replays illustrative data and accepts CSV exported by the recovered sketch. It has no serial or actuation interface. The Python script below validates the archived 22-field telemetry schema and ignores optional event fields. Use Python 3.9+ with no third-party dependencies:

    python ground-station/parse_telemetry.py path/to/flight.csv

This is new retrospective tooling, not the 2026 GCS. The CDR 26-field and 21-field schemas differ; do not silently ingest them as the recovered format.