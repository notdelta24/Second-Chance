#include <Servo.h>

// Define the pins for the buttons, servos, buzzer, and LED
const int raiseButtonPin = 6;   // Button to raise the platform
const int lowerButtonPin = 7;   // Button to lower the platform
const int servoPin1 = 9;        // Pin for the first servo motor
const int servoPin2 = 10;       // Pin for the second servo motor
const int servoPin3 = 11;       // Pin for the third servo motor (reverse)
const int servoPin4 = 12;       // Pin for the fourth servo motor (reverse)
const int buzzerPin = 8;        // Pin for the buzzer
const int ledPin = 2;          // Pin for the LED

// Create servo objects
Servo myServo1;
Servo myServo2;
Servo myServo3;
Servo myServo4;

// Define debounce interval
const unsigned long debounceInterval = 50; // milliseconds

// Variables to store the previous button states
int raiseButtonState = HIGH;
int lowerButtonState = HIGH;

// Variables to store the last debounce times
unsigned long lastDebounceTimeRaise = 0;
unsigned long lastDebounceTimeLower = 0;

// Flag variables to track platform state
bool raisingPlatform = false;
bool loweringPlatform = false;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Attach servos to their pins
  myServo1.attach(servoPin1);
  myServo2.attach(servoPin2);
  myServo3.attach(servoPin3);
  myServo4.attach(servoPin4);

  // Set button pins as inputs and enable internal pull-up resistors
  pinMode(raiseButtonPin, INPUT_PULLUP);
  pinMode(lowerButtonPin, INPUT_PULLUP);

  // Set buzzer and LED pins as outputs
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
}




void loop() {
  // Read the current state of the raise button
  int currentRaiseButtonState = digitalRead(raiseButtonPin);
  unsigned long currentTime = millis();

  if (currentRaiseButtonState != raiseButtonState) {//1st time curr must be low
    if ((currentTime - lastDebounceTimeRaise) > debounceInterval) {
      lastDebounceTimeRaise = currentTime;
      raiseButtonState = currentRaiseButtonState;//so now raise is low
      if (raiseButtonState == HIGH) {// so first time around this will never run
        raisingPlatform = true;
        loweringPlatform = false;
      } else {//only this will run
        raisingPlatform = false;
      }
    }
  }



 // Read the current state of the lower button
  int currentLowerButtonState = digitalRead(lowerButtonPin);

  if (currentLowerButtonState != lowerButtonState) {
    if ((currentTime - lastDebounceTimeLower) > debounceInterval) {
      lastDebounceTimeLower = currentTime;
      lowerButtonState = currentLowerButtonState;
   
      if (lowerButtonState == HIGH) {
        loweringPlatform = true;
        raisingPlatform = false;
      } else {
        loweringPlatform = false;
      }
    }
  }

  // Process platform movement based on button states
  if (raisingPlatform) {
    Serial.println("Raising the platform...");
    myServo1.write(180); // Rotate in one direction
    myServo2.write(180); // Rotate in one direction
    myServo3.write(0);   // Rotate in the opposite direction
    myServo4.write(0);   // Rotate in the opposite direction
    digitalWrite(buzzerPin, HIGH); // Turn on the buzzer
    digitalWrite(ledPin, HIGH);    // Turn on the LED
  } else if (loweringPlatform) {
    Serial.println("Lowering the platform...");
    myServo1.write(0);   // Rotate in the opposite direction
    myServo2.write(0);   // Rotate in the opposite direction
    myServo3.write(180); // Rotate in one direction
    myServo4.write(180); // Rotate in one direction
    digitalWrite(buzzerPin, LOW);  // Turn off the buzzer
    digitalWrite(ledPin, LOW);     // Turn off the LED
  } else {
    Serial.println("Stopping the platform...");
    myServo1.write(90);  // Stop the servo (neutral position)
    myServo2.write(90);  // Stop the servo (neutral position)
    myServo3.write(90);  // Stop the servo (neutral position)
    myServo4.write(90);  // Stop the servo (neutral position)
    digitalWrite(buzzerPin, LOW);  // Turn off the buzzer
    digitalWrite(ledPin, LOW);     // Turn off the LED
  }
}
