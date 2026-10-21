// DC Motor Switching Circuit
// Turns a DC motor on and off every second using an NPN transistor (2N2222)
// as a low-side switch. Pin 9 drives the transistor base through a 1 kΩ resistor.

const int MOTOR_PIN = 9;   // Arduino pin connected to the transistor base

void setup() {
  pinMode(MOTOR_PIN, OUTPUT);
}

void loop() {
  digitalWrite(MOTOR_PIN, HIGH);  // Transistor on  → motor runs
  delay(1000);                    // Wait 1 second
  digitalWrite(MOTOR_PIN, LOW);   // Transistor off → motor stops
  delay(1000);                    // Wait 1 second
}
