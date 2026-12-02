"""Post-project offline parser for the recovered FSW 22-field CSV format."""
import csv, sys, math
FIELDS = "TEAM_ID MISSION_TIME PACKET_COUNT MODE STATE ALTITUDE TEMPERATURE PRESSURE VOLTAGE CURRENT GYRO_R GYRO_P GYRO_Y ACCEL_R ACCEL_P ACCEL_Y GPS_TIME GPS_ALTITUDE GPS_LATITUDE GPS_LONGITUDE GPS_SATS CMD_ECHO".split()

def parse(path):
    with open(path, newline="", encoding="utf-8-sig") as source:
        reader = csv.reader(source)
        for line, row in enumerate(reader, 1):
            if not row or not any(row):
                continue
            if row[0].strip() == "TEAM_ID":
                if [s.strip() for s in row[:22]] != FIELDS:
                    raise ValueError(f"Line {line}: unexpected CSV schema")
                continue
            if len(row) < 22 or row[0].strip() != "1118" or row[3] not in ("F", "S") or (len(row) > 22 and row[22] != ""):
                raise ValueError(f"Line {line}: not Team 1118 recovered schema")
            record = dict(zip(FIELDS, row))
            for key in ("ALTITUDE", "VOLTAGE", "CURRENT", "PRESSURE"):
                value = float(record[key])
                if not math.isfinite(value):
                    raise ValueError(f"Line {line}: invalid {key}")
                record[key] = value
            record["PACKET_COUNT"] = int(record["PACKET_COUNT"])
            yield record

if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("Usage: python parse_telemetry.py telemetry.csv")
    rows = list(parse(sys.argv[1]))
    if not rows:
        raise SystemExit("No packets")
    print(f"Packets: {len(rows)} | Maximum altitude: {max(x['ALTITUDE'] for x in rows):.1f} m")
    print("Offline analysis; input provenance must be verified separately.")
