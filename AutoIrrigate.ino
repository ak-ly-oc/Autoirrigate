#include <dummy.h>

// Define the pins for the sensors, LEDs, buzzer, and relay
const int soilMoisturePin = 34; // Analog pin for soil moisture sensor
const int greenLED = 25; // Digital pin for green LED
const int redLED = 26; // Digital pin for red LED
const int buzzerPin = 27; // Digital pin for buzzer
const int relayPin = 14; // Digital pin for relay to control the irrigation tap

// Threshold values for soil moisture
const int maxMoisture = 3000; // Maximum moisture level (adjust based on sensor readings)
const int minMoisture = 1000; // Minimum moisture level (adjust based on sensor readings)

void setup() {
  // Initialize serial communication
  Serial.begin(115200);

  // Set the LED, buzzer, and relay pins as outputs
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzerPin, OUTPUT); // Corrected from buzerPin to buzzerPin
  pinMode(relayPin, OUTPUT);

  // Initialize the system
  Serial.println("AutoIrrigate: Smart Soil Moisture Monitoring and Irrigation System");
  Serial.println("System Initialized");
}

void loop() {
  // Read the soil moisture value
  int soilMoistureValue = analogRead(soilMoisturePin);

  // Print the soil moisture value to the serial monitor for debugging
  Serial.print("Soil Moisture Value: ");
  Serial.println(soilMoistureValue);

  // Check if the soil moisture is at maximum level
  if (soilMoistureValue >= maxMoisture) {
    // Turn off the red LED and relay, and blink the green LED
    digitalWrite(redLED, LOW);
    digitalWrite(relayPin, LOW);
    digitalWrite(greenLED, HIGH);
    delay(500);
    digitalWrite(greenLED, LOW);
    delay(500);
    Serial.println("Soil moisture at maximum level. Green LED blinking.");
  }
  // Check if the soil moisture is at minimum level
  else if (soilMoistureValue <= minMoisture) {
    // Turn off the green LED and relay, and blink the red LED
    digitalWrite(greenLED, LOW);
    digitalWrite(relayPin, HIGH); // Turn on the irrigation tap
    digitalWrite(redLED, HIGH);
    delay(1000);
    digitalWrite(redLED, LOW);
    delay(1000);
    Serial.println("Soil moisture at minimum level. Red LED blinking and irrigation tap ON.");
  }
  // Check for any faults in the system
  else {
    // Turn off the green and red LEDs, and turn on the buzzer and print fault message
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzerPin, HIGH); // Corrected from buzerPin to buzzerPin
    Serial.println("Fault detected in your irrigation system");
    delay(1000);
    digitalWrite(buzzerPin, LOW); // Corrected from buzerPin to buzzerPin
    delay(1000);
  }
}
