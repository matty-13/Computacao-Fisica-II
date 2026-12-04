#include <Arduino.h>

#define distSensorPin A0 // Pin connected to the distance sensor

int distance; // Variable to store the distance value

void setup() {
  Serial.begin(9600); // Initialize serial communication at 9600 baud rate
}

void loop() {
  distance = analogRead(distSensorPin); // Read the analog value from the distance sensor
  distance = map(distance, 470, 223, 150, 490); // Map the analog value to a distance range (0-100 cm)
  Serial.print("Distance: "); // Print the label
  Serial.println(distance); // Print the distance value
  delay(100); // Wait for 1 second before the next reading
}

