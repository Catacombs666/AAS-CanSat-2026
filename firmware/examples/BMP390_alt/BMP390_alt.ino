#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP3XX.h>
Adafruit_BMP3XX bmp;
// Sea level pressure in hPa. Update this to your local pressure for 100% accurate absolute altitude!
#define SEALEVELPRESSURE_HPA (1013.25)
void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 5000); // Wait up to 5 seconds for PC connection
  
  Serial.println("BMP390 Sensor Test started...");
  
  // Initialize over I2C
  if (!bmp.begin_I2C()) { 
    Serial.println("Could not find a valid BMP390 sensor, check wiring!");
    while (1); // Halt execution forever if sensor is missing
  }
  // Set up oversampling and filter initialization (Recommended settings for drones/CanSats)
  bmp.setTemperatureOversampling(BMP3_OVERSAMPLING_8X);
  bmp.setPressureOversampling(BMP3_OVERSAMPLING_4X);
  bmp.setIIRFilterCoeff(BMP3_IIR_FILTER_COEFF_3);
  bmp.setOutputDataRate(BMP3_ODR_50_HZ);
}
void loop() {
  if (!bmp.performReading()) {
    Serial.println("Failed to perform reading :(");
    return;
  }
  
  Serial.print("Temperature = ");
  Serial.print(bmp.temperature);
  Serial.println(" *C");
  Serial.print("Pressure = ");
  Serial.print(bmp.pressure / 100.0);
  Serial.println(" hPa");
  Serial.print("Approx. Altitude = ");
  Serial.print(bmp.readAltitude(SEALEVELPRESSURE_HPA));
  Serial.println(" m");
  Serial.println("--------------------");
  delay(1000); // Take a reading every 1 second
}