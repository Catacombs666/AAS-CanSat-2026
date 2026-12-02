#include <Wire.h> 
#include <SparkFun_u-blox_GNSS_v3.h> 

SFE_UBLOX_GNSS myGNSS;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 5000);
  
  Serial.println("Ublox M10 GNSS Test Started...");

  Wire.begin(); // Start I2C bus

  // Attempt connection over I2C
  if (myGNSS.begin() == false) {
    Serial.println("u-blox GNSS not detected. Please check wiring!");
    while (1); 
  }

  // Set the I2C port to output UBX messages (Sparkfun library default)
  myGNSS.setI2COutput(COM_TYPE_UBX); 
  
  // Set the frequency to 1Hz (1 reading per second) to save processing power on the ground
  myGNSS.setNavigationFrequency(1); 
  
  Serial.println("GNSS module found! Waiting for satellites...");
}

void loop() {
  // Check if we have new GNSS data available
  if (myGNSS.getPVT() == true) { // PVT = Position, Velocity, Time
    
    long latitude = myGNSS.getLatitude();
    long longitude = myGNSS.getLongitude();
    long raw_altitude_mm = myGNSS.getAltitudeMSL(); // Mean Sea Level altitude in millimeters
    byte satellites = myGNSS.getSIV(); // Satellites In View
    
    Serial.print("Lat: ");
    Serial.print(latitude / 10000000.0, 7); // Print with 7 decimal places
    
    Serial.print(" | Lon: ");
    Serial.print(longitude / 10000000.0, 7);
    
    Serial.print(" | Alt(m): ");
    Serial.print(raw_altitude_mm / 1000.0, 2); 
    
    Serial.print(" | Satellites: ");
    Serial.println(satellites);
    
  } else {
    // Note: getPVT() will often handle its own pacing, but if no lock, we can wait a bit.
    Serial.println("Waiting for GNSS fix...");
    delay(1000);
  }
}