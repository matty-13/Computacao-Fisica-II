#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define distSensorPin A0 // Pin connected to the distance sensor
#define ledPin 6
#define ledPinD2 2
#define ledCount 30
#define distanceThreshold 50
#define maxBrightnessDistance 470
#define minLedBrightness 20
#define maxLedBrightness 60

Adafruit_NeoPixel leds(ledCount, ledPin, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel ledsD2(ledCount, ledPinD2, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600); // Initialize serial communication at 9600 baud rate
  leds.begin();
  leds.setBrightness(minLedBrightness);
  leds.clear();
  leds.show();
  ledsD2.begin();
  ledsD2.setBrightness(minLedBrightness);
  ledsD2.clear();
  ledsD2.show();
}

void loop() {
  int distance = analogRead(distSensorPin); // Read the analog value from the distance sensor
  Serial.print("Distance: "); // Print the label
  Serial.println(distance); // Print the distance value
  distance = analogRead(distSensorPin); // Read the analog value from the distance sensor
  distance = map(distance, 470, 223, 150, 490); // Map the analog value to a distance range (0-100 cm)

  if (distance >= distanceThreshold) {
    int brightness = map(distance, distanceThreshold, maxBrightnessDistance,
                         minLedBrightness, maxLedBrightness);
    brightness = constrain(brightness, minLedBrightness, maxLedBrightness);
    leds.setBrightness(brightness);
    leds.fill(leds.Color(255, 255, 255));
    ledsD2.setBrightness(brightness);
    ledsD2.fill(ledsD2.Color(255, 255, 255));
  } else {
    leds.clear();
    ledsD2.clear();
  }
  leds.show();
  ledsD2.show();

  delay(100); // Wait for 1 second before the next reading
}

