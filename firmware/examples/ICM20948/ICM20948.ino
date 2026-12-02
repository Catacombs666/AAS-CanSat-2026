
#include <Adafruit_ICM20X.h>
#include <Adafruit_ICM20948.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
Adafruit_ICM20948 icm;
void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 5000);
  
  Serial.println("Adafruit ICM20948 Test Initialization...");
  if (!icm.begin_I2C()) {
    Serial.println("Failed to find ICM20948 chip. Check I2C wiring!");
    while (1);
  }
  Serial.println("ICM20948 Found and Ready!");
}
void loop() {
  // Create variables to hold the sensor data
  sensors_event_t accel, gyro, mag, temp;
  
  // Grab the data from the sensor
  icm.getEvent(&accel, &gyro, &temp, &mag);
  // Print Acceleration
  Serial.print("Accel X: "); Serial.print(accel.acceleration.x);
  Serial.print(" Y: "); Serial.print(accel.acceleration.y);
  Serial.print(" Z: "); Serial.print(accel.acceleration.z);
  Serial.println(" m/s^2");
  // Print Gyroscope (rotation speed)
  Serial.print("Gyro X: "); Serial.print(gyro.gyro.x);
  Serial.print(" Y: "); Serial.print(gyro.gyro.y);
  Serial.print(" Z: "); Serial.print(gyro.gyro.z);
  Serial.println(" rad/s");
  
  // Print Magnetometer (compass)
  Serial.print("Mag X: "); Serial.print(mag.magnetic.x);
  Serial.print(" Y: "); Serial.print(mag.magnetic.y);
  Serial.print(" Z: "); Serial.print(mag.magnetic.z);
  Serial.println(" uT");
  
  Serial.println();
  delay(1000);
}