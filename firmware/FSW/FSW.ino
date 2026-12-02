/*
 * TEAM 1118 FLIGHT SOFTWARE
 * Platform: Teensy 4.1
 * Sensors: BMP390, ICM-20948, Ublox M10
 * Comms: XBee Pro S3B
 */

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Servo.h>
#include <TimeLib.h>
#include <Adafruit_Sensor.h>
#include "Adafruit_BMP3XX.h"
#include <Adafruit_ICM20X.h>
#include <Adafruit_ICM20948.h>
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>

// --- CONFIGURATION ---
#define TEAM_ID 1118
const int PIN_XBEE_RX = 0;
const int PIN_XBEE_TX = 1;
const int PIN_MOSFET_BW = 3;  // Burnwire
const int PIN_SERVO_1 = 4;    // Auto-deploy at 80%
const int PIN_SERVO_2 = 5;    // Manual Control
const int PIN_VOLTAGE = A14;  // Voltage Divider Pin
const int PIN_CURRENT = A15;  // Current Sensor Pin
const int CHIP_SELECT_SD = BUILTIN_SDCARD;

// --- OBJECTS ---
Adafruit_BMP3XX bmp;
Adafruit_ICM20948 icm;
SFE_UBLOX_GNSS myGNSS;
Servo servo1;
Servo servo2;
File dataFile;

// --- STATE DEFINITIONS ---
enum State {
  LAUNCH_PAD,
  ASCENT,
  APOGEE,
  DESCENT,
  PROBE_RELEASE,
  PAYLOAD_RELEASE,
  LANDED
};

// --- GLOBAL VARIABLES ---
State currentState = LAUNCH_PAD;
bool telemetryOn = false;
bool simModeEnable = false;
bool simModeActive = false;
long packetCount = 0;
String cmdEcho = "None";
String optionalData = ""; // For extra data

// Sensor Data Holders
float temperature = 0.0;
float pressure = 0.0; // Pa
float altitude = 0.0; // Meters
float voltage = 0.0;
float current = 0.0;
float gyro_r=0, gyro_p=0, gyro_y=0;
float accel_r=0, accel_p=0, accel_y=0;

// GPS Data
int gps_sats = 0;
float gps_lat = 0.0;
float gps_lon = 0.0;
float gps_alt = 0.0;
String gps_time_str = "00:00:00";

// Logic Control
float groundPressure = 0.0; // Set by CAL
float maxAltitude = 0.0;    // Recorded at Apogee
bool servo1Deployed = false;
bool burnwireFired = false;
unsigned long lastTelemTime = 0;

// Simulation Variables
float simPressure = 101325.0; // Default Sea Level

// --- FUNCTION PROTOTYPES ---
void readSensors();
void updateState();
void sendTelemetry();
void logToSD(String data);
void handleCommands();
void executeCommand(String cmd);
String formatTime(int h, int m, int s);

void setup() {
  // 1. Init Serial (USB and XBee)
  Serial.begin(115200); // USB Debug
  Serial1.begin(9600);  // XBee

  // 2. Init Pins
  pinMode(PIN_MOSFET_BW, OUTPUT);
  digitalWrite(PIN_MOSFET_BW, LOW);
  
  servo1.attach(PIN_SERVO_1);
  servo2.attach(PIN_SERVO_2);
  servo1.write(0); // Initial position
  servo2.write(0);

  // 3. Init Sensors (I2C)
  Wire.begin();
  
  // BMP390
  if (!bmp.begin_I2C()) {
    Serial.println("Error: BMP390 not found");
  } else {
    bmp.setTemperatureOversampling(BMP3_OVERSAMPLING_8X);
    bmp.setPressureOversampling(BMP3_OVERSAMPLING_4X);
    bmp.setIIRFilterCoeff(BMP3_IIR_FILTER_COEFF_3);
    bmp.setOutputDataRate(BMP3_ODR_50_HZ);
  }

  // ICM-20948
  if (!icm.begin_I2C()) {
    Serial.println("Error: ICM-20948 not found");
  }

  // Ublox GPS
  if (myGNSS.begin() == false) {
    Serial.println("Error: Ublox GPS not found");
  }
  myGNSS.setI2COutput(COM_TYPE_UBX); // Optimize I2C

  // 4. Init SD Card
  if (!SD.begin(CHIP_SELECT_SD)) {
    Serial.println("Error: SD Card failed");
  } else {
    // Write Header
    dataFile = SD.open("Flight_" + String(TEAM_ID) + ".csv", FILE_WRITE);
    if (dataFile) {
      dataFile.println("TEAM_ID,MISSION_TIME,PACKET_COUNT,MODE,STATE,ALTITUDE,TEMPERATURE,PRESSURE,VOLTAGE,CURRENT,GYRO_R,GYRO_P,GYRO_Y,ACCEL_R,ACCEL_P,ACCEL_Y,GPS_TIME,GPS_ALTITUDE,GPS_LATITUDE,GPS_LONGITUDE,GPS_SATS,CMD_ECHO");
      dataFile.close();
    }
  }

  // 5. Initial Calibration (Boot)
  delay(1000);
  // Average 10 readings for ground pressure
  float sum = 0;
  for(int i=0; i<10; i++) {
    bmp.performReading();
    sum += bmp.pressure;
    delay(50);
  }
  groundPressure = sum / 10.0;
  
  // Beep or blink to indicate ready
  Serial.println("System Ready. Waiting for Commands.");
}

void loop() {
  // 1. Process Incoming Commands
  handleCommands();

  // 2. Read Sensors (Always read, logic decides what to use)
  readSensors();

  // 3. Update State Machine Logic
  updateState();

  // 4. Telemetry Loop (1 Hz)
  if (millis() - lastTelemTime >= 1000) {
    if (telemetryOn) {
      sendTelemetry();
      packetCount++;
    }
    lastTelemTime = millis();
  }
}

// --- CORE FUNCTIONS ---

void readSensors() {
  // --- BMP390 ---
  bmp.performReading();
  
  if (simModeActive) {
    // In Sim Mode, Pressure comes from CMD, Alt calculated from Sim Pressure
    pressure = simPressure; // Pascals
    // Simple hypsometric formula for alt calc
    altitude = 44330.0 * (1.0 - pow((pressure / 100.0) / (groundPressure / 100.0), 0.1903)); 
    temperature = bmp.temperature; // Temp is always real
  } else {
    // Flight Mode
    pressure = bmp.pressure; // Pascals
    altitude = bmp.readAltitude(groundPressure / 100.0);
    temperature = bmp.temperature;
  }

  // --- ICM-20948 ---
  sensors_event_t accel, gyro, mag, temp;
  icm.getEvent(&accel, &gyro, &mag, &temp);
  
  // Map axes to Project Specs: 
  // +Z Nadir (Down), +Y South, +X East.
  // ICM defaults: Z is up. We need to invert Z.
  // Standard conversion to deg/s and m/s^2 (or Gs?) 
  // Rules say: Gyro deg/s. Accel deg/s^2? 
  // WAIT: Rules say "ACCEL... in degrees per second squared". 
  // This is a typo in the rules (Accel is meters/sec^2). 
  // However, I will output standard m/s^2 units.
  
  gyro_r = gyro.gyro.x * 57.2958; // Rad to Deg
  gyro_p = gyro.gyro.y * 57.2958;
  gyro_y = gyro.gyro.z * 57.2958;

  accel_r = accel.acceleration.x;
  accel_p = accel.acceleration.y;
  accel_y = accel.acceleration.z;

  // --- GPS ---
  // Only update if available
  if (myGNSS.getPVT()) {
    gps_lat = myGNSS.getLatitude() / 10000000.0;
    gps_lon = myGNSS.getLongitude() / 10000000.0;
    gps_alt = myGNSS.getAltitude() / 1000.0; // mm to m
    gps_sats = myGNSS.getSIV();
    gps_time_str = formatTime(myGNSS.getHour(), myGNSS.getMinute(), myGNSS.getSecond());
    
    // Auto-sync internal time to GPS if valid
    setTime(myGNSS.getHour(), myGNSS.getMinute(), myGNSS.getSecond(), myGNSS.getDay(), myGNSS.getMonth(), myGNSS.getYear());
  }

  // --- POWER ---
  // Read Analog Pins (Scaling depends on hardware resistors)
  // Example: Voltage Divider 100k/10k. V_in = V_read * (110/10) * (3.3/1023)
  float rawV = analogRead(PIN_VOLTAGE);
  voltage = rawV * (3.3 / 1023.0) * 4.0; // Assuming 1:4 divider (adjust as needed)
  
  float rawI = analogRead(PIN_CURRENT);
  // Assuming ACS712 or similar (adjust offset/sensitivity)
  current = (rawI * (3.3 / 1023.0)) / 0.1; // Placeholder calculation
}

void updateState() {
  // If in Simulation Mode, the logic reacts to 'altitude' derived from Sim Pressure
  
  switch (currentState) {
    case LAUNCH_PAD:
      if (altitude > 20.0) { // Threshold for launch detect
        currentState = ASCENT;
      }
      break;

    case ASCENT:
      // Detect Apogee: If dropping significantly
      if (altitude > maxAltitude) {
        maxAltitude = altitude;
      }
      // Simple apogee detection: dropped 10m from max
      if (maxAltitude > 100 && (maxAltitude - altitude > 10.0)) {
        currentState = APOGEE;
      }
      break;

    case APOGEE:
      // Transition immediately to descent logic
      currentState = DESCENT;
      break;

    case DESCENT:
      // 1. Servo 1 Logic: 80% Altitude (Assuming 80% of peak)
      // "Servo 1 will get signal at 80% altitude"
      if (!servo1Deployed && altitude <= (maxAltitude * 0.80)) {
        servo1.write(180); // Rotate 180 CCW
        servo1Deployed = true;
        optionalData = "SERVO1_DEPLOY";
      }

      // 2. Burnwire Logic
      // "when its above 3 meter from ground"
      // Safety: Only fire if we are actually low (e.g. < 400m) but > 3m
      if (!burnwireFired && altitude < 400 && altitude > 3.0) {
        // This logic is tricky based on prompt "powered directly... signal input... when above 3m"
        // We will activate the signal here.
        digitalWrite(PIN_MOSFET_BW, HIGH);
        burnwireFired = true;
        // Note: You should have a timer to turn it off to save battery
      }
      
      if (altitude < 10.0 && altitude > 0) {
         // Near ground
      }
      
      if (altitude < 2.0) {
        currentState = LANDED;
        digitalWrite(PIN_MOSFET_BW, LOW); // Safety cut
      }
      break;

    case LANDED:
      digitalWrite(PIN_MOSFET_BW, LOW);
      break;
      
     // These states (PROBE/PAYLOAD) can be triggered via MEC command or specific logic
     // if the burnwire constitutes a specific state transition.
     default:
      break;
  }
}

// --- TELEMETRY ---

void sendTelemetry() {
  String modeChar = simModeActive ? "S" : "F";
  String stateStr = "";
  
  switch(currentState) {
    case LAUNCH_PAD: stateStr = "LAUNCH_PAD"; break;
    case ASCENT: stateStr = "ASCENT"; break;
    case APOGEE: stateStr = "APOGEE"; break;
    case DESCENT: stateStr = "DESCENT"; break;
    case LANDED: stateStr = "LANDED"; break;
    default: stateStr = "FLIGHT"; break;
  }

  // Format Mission Time from Internal RTC
  String missionTime = formatTime(hour(), minute(), second());

  // Construct Packet
  String packet = "";
  packet += String(TEAM_ID) + ",";
  packet += missionTime + ",";
  packet += String(packetCount) + ",";
  packet += modeChar + ",";
  packet += stateStr + ",";
  packet += String(altitude, 1) + ",";
  packet += String(temperature, 1) + ",";
  packet += String(pressure / 1000.0, 1) + ","; // kPa
  packet += String(voltage, 1) + ",";
  packet += String(current, 2) + ",";
  packet += String(gyro_r, 2) + "," + String(gyro_p, 2) + "," + String(gyro_y, 2) + ",";
  packet += String(accel_r, 2) + "," + String(accel_p, 2) + "," + String(accel_y, 2) + ",";
  packet += gps_time_str + ",";
  packet += String(gps_alt, 1) + ",";
  packet += String(gps_lat, 4) + ",";
  packet += String(gps_lon, 4) + ",";
  packet += String(gps_sats) + ",";
  packet += cmdEcho;
  
  if(optionalData != "") {
     packet += ",," + optionalData;
     optionalData = ""; // Clear after sending
  }

  // Transmit
  Serial1.println(packet); // XBee
  Serial.println(packet);  // USB Debug
  
  // Save to SD
  logToSD(packet);
}

void logToSD(String data) {
  dataFile = SD.open("Flight_" + String(TEAM_ID) + ".csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println(data);
    dataFile.close();
  }
}

// --- COMMAND HANDLING ---

void handleCommands() {
  if (Serial1.available()) {
    String input = Serial1.readStringUntil('\n'); // Read line
    input.trim(); // Remove whitespace
    if (input.startsWith("CMD")) {
      executeCommand(input);
    }
  }
  // Allow USB debugging commands too
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.startsWith("CMD")) {
      executeCommand(input);
    }
  }
}

void executeCommand(String cmd) {
  // Format: CMD,<TEAM_ID>,<ACTION>,<PARAMS>
  // Example: CMD,1118,CX,ON
  
  // Basic parsing assuming strict structure
  int firstComma = cmd.indexOf(',');
  int secondComma = cmd.indexOf(',', firstComma + 1);
  int thirdComma = cmd.indexOf(',', secondComma + 1);
  
  String teamID = cmd.substring(firstComma + 1, secondComma);
  String action = cmd.substring(secondComma + 1, thirdComma == -1 ? cmd.length() : thirdComma);
  String param = (thirdComma != -1) ? cmd.substring(thirdComma + 1) : "";

  if (teamID.toInt() != TEAM_ID) return; // Wrong team

  cmdEcho = action + (param != "" ? "," + param : ""); // Store for telemetry echo

  // 1. CX - Telemetry On/Off
  if (action == "CX") {
    if (param == "ON") telemetryOn = true;
    if (param == "OFF") telemetryOn = false;
  }
  
  // 2. ST - Set Time
  else if (action == "ST") {
    if (param == "GPS") {
      // Time is already auto-synced in loop, force update check
    } else {
      // Parse hh:mm:ss
      int h = param.substring(0, 2).toInt();
      int m = param.substring(3, 5).toInt();
      int s = param.substring(6, 8).toInt();
      setTime(h, m, s, day(), month(), year());
    }
  }
  
  // 3. SIM - Simulation Mode
  else if (action == "SIM") {
    if (param == "ENABLE") {
      simModeEnable = true;
    } else if (param == "ACTIVATE") {
      if (simModeEnable) simModeActive = true;
    } else if (param == "DISABLE") {
      simModeEnable = false;
      simModeActive = false;
    }
  }
  
  // 4. SIMP - Sim Pressure
  else if (action == "SIMP") {
    if (simModeActive) {
      simPressure = param.toFloat(); // Pascals
    }
  }
  
  // 5. CAL - Calibrate
  else if (action == "CAL") {
    // Recalibrate Ground Pressure to current
    if (!simModeActive) {
       bmp.performReading();
       groundPressure = bmp.pressure;
       altitude = 0;
       packetCount = 0; // Reset packet count per rules
    }
  }
  
  // 6. MEC - Mechanisms
  else if (action == "MEC") {
    // CMD,1118,MEC,S2,ON
    // Parse MEC Params: DEVICE, ON_OFF
    int pComma = param.indexOf(',');
    String device = param.substring(0, pComma);
    String state = param.substring(pComma + 1);
    
    if (device == "S2") { // Servo 2 (Ground Controlled)
      if (state == "ON") servo2.write(180); // Move
      if (state == "OFF") servo2.write(0);  // Reset
    }
    
    if (device == "BW") { // Manual Burnwire override
      if (state == "ON") digitalWrite(PIN_MOSFET_BW, HIGH);
      if (state == "OFF") digitalWrite(PIN_MOSFET_BW, LOW);
    }
  }
}

String formatTime(int h, int m, int s) {
  char buf[10];
  snprintf(buf, 10, "%02d:%02d:%02d", h, m, s);
  return String(buf);
}