#include <Servo.h>

Servo myServo1; // Rotates at 80% descent
Servo myServo2; // Rotates on ground command

const int mosfetPin = 6; // Pin controlling the Burnwire MOSFET Gate

void setup() {
  Serial.begin(115200);
  
  // Attach Servos to pins
  myServo1.attach(4);
  myServo2.attach(5);
  
  // Setup Mosfet Pin as an output provider
  pinMode(mosfetPin, OUTPUT);
  digitalWrite(mosfetPin, LOW); // Start with burnwire OFF for safety

  Serial.println("Starting Servo & Burnwire Automated Test Sequence...");
}

void loop() {
  // --- SERVO TEST ---
  Serial.println("Moving Servos to 0 degrees...");
  myServo1.write(0);
  myServo2.write(0);
  delay(2000); // Wait 2 seconds

  Serial.println("Moving Servos to 180 degrees counter-clockwise...");
  myServo1.write(180);
  myServo2.write(180);
  delay(2000);

  Serial.println("Resetting Servos to 90 degrees (center)...");
  myServo1.write(90);
  myServo2.write(90);
  delay(2000);

  // --- MOSFET BURNWIRE TEST ---
  // WARNING: Connect a small LED/resistor OR a multimeter across your burnwire circuit for this bench test! 
  // Don't burn through real wire/nylon repeatedly on your desk.
  Serial.println(">> TRIGGERING BURNWIRE (MOSFET ON) FOR 3 SECONDS <<");
  
  digitalWrite(mosfetPin, HIGH); // Sends 3.3V to MOSFET Gate, opening the floodgates for battery current
  delay(3000); 
  
  Serial.println(">> BURNWIRE OFF <<");
  digitalWrite(mosfetPin, LOW); // Closes the gate.
  
  Serial.println("Test sequence complete. Restarting in 5 seconds...");
  Serial.println();
  delay(5000); 
}