void setup() {
  // Start the USB connection to your PC (for debugging)
  Serial.begin(115200);  
  while (!Serial && millis() < 5000);
  
  // Start the hardware serial connection to the XBee.
  // CRITICAL: Ensure this baud rate (9600) matches the baud rate your XBee modules are configured to use in XCTU! 
  // It might be 9600 or 115200.
  Serial1.begin(9600); 
  
  Serial.println("XBee Passthrough Test Started.");
  Serial.println("Any text typed into this Serial Monitor will be sent to the Ground Station.");
  Serial.println("Any text received from the Ground Station will output below:");
  Serial.println("---------------------------------------------------------------");
}

void loop() {
  // 1. Listen for incoming Ground Station messages via XBee!
  if (Serial1.available()) {
    char incomingChar = Serial1.read();
    Serial.print(incomingChar); // Print it to your Teensy Serial Monitor
  }

  // 2. If we type data in our Teensy PC Serial Monitor, send it wirelessly over the XBee!
  if (Serial.available()) {
    char outgoingChar = Serial.read();
    Serial1.print(outgoingChar);
  }
}