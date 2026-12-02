# Recovered firmware

Original surviving sketches are archived here for historical reference. **Not flight-qualified; do not connect actuators or energize release mechanisms using this code.** The original source has not been repaired, compiled or hardware tested. Each Arduino sketch has its own directory. The alternate BMP390 sketch was retained separately.

Target: Teensy 4.1. Dependencies in FSW.ino: Wire, SPI, SD, Servo, TimeLib, Adafruit Unified Sensor, Adafruit BMP3XX, Adafruit ICM20X, Adafruit ICM20948 and SparkFun u-blox GNSS Arduino Library (API as imported in original sketch). Versions were not recovered.

## Known gaps
- CDR selects INA226; surviving FSW uses analog voltage/current estimates with placeholder scale factors.
- CDR page 70 specifies 26 fields; surviving FSW outputs 22 fields plus optional event data; CDR page 103 gives a separate 21-field schema.
- GPS steering, complete reset persistence, calibrated measurements and release timing are not demonstrated by the surviving sketch.
- The release logic does not match the specified near-ground release requirement and lacks a verified timeout. Simulation mode is not electrically isolated from actuation.
- Code comments and historical flowchart are not verified wiring or operational instructions.

Use the reconstructed browser dashboard for **offline visualization only**; it cannot control hardware. See [engineering review](../docs/engineering-review.md).