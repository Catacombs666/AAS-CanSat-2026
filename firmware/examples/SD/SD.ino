#include <SD.h>
#include <SPI.h>

// Teensy 4.1 maps BUILTIN_SDCARD to its onboard slot automatically
const int chipSelect = BUILTIN_SDCARD;
File dataFile;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 5000);
  
  Serial.print("Initializing SD card...");

  // See if the card is present and can be initialized
  if (!SD.begin(chipSelect)) {
    Serial.println("SD initialization failed! Check if SD card is inserted properly.");
    return;
  }
  Serial.println("SD initialization complete.");

  // Open the file. Note that only one file can be open at a time.
  // FILE_WRITE mode will create the file if it doesn't exist, and append to the end if it does.
  dataFile = SD.open("flight.txt", FILE_WRITE);

  // If the file opened correctly, write to it:
  if (dataFile) {
    Serial.println("Writing log entry to flight.txt...");
    
    // Write a CSV style header
    dataFile.println("Time(ms), Alt(m), Temp(C)");
    
    // Write some dummy data representing telemetry
    dataFile.println("1000, 10.5, 23.4");
    dataFile.println("2000, 15.2, 23.1");
    
    // ALWAYS close the file immediately after writing chunks of data so you don't corrupt the file if power cuts out!
    dataFile.close(); 
    Serial.println("Data saved & file closed safely.");
  } else {
    // If the file didn't open, print an error
    Serial.println("Error opening flight.txt");
  }
  
  // --- VERIFICATION STEP ---
  // Re-open the file in read mode to print what we just saved
  dataFile = SD.open("flight.txt");
  if (dataFile) {
    Serial.println("\n--- Reading back from flight.txt ---");
    while (dataFile.available()) {
      Serial.write(dataFile.read()); // Stream it line by line to the Serial Monitor
    }
    dataFile.close();
  }
}

void loop() {
  // We only log once in this test, so loop is empty.
}