#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define distSensorPin A0 // Pin connected to the distance sensor
#define ledPin 6
#define ledPinD2 2
#define ledCount 30
#define initialLedCount 3
#define maxLedBrightness 60

Adafruit_NeoPixel leds(ledCount, ledPin, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel ledsD2(ledCount, ledPinD2, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600); // Initialize serial communication at 9600 baud rate
  leds.begin();
  leds.setBrightness(maxLedBrightness);
  leds.clear();
  leds.show();
  ledsD2.begin();
  ledsD2.setBrightness(maxLedBrightness);
  ledsD2.clear();
  ledsD2.show();
}

void loop() {
  int sensorReading = analogRead(distSensorPin);
  Serial.print("Sensor reading: ");
  Serial.print(sensorReading);

  int pixelsToLight = map(sensorReading, 80, 440,
                          initialLedCount, ledCount);
  pixelsToLight = constrain(pixelsToLight, 0, ledCount);
  Serial.print(" | Pixels lit: ");
  Serial.println(pixelsToLight);

  leds.clear();
  ledsD2.clear();
  if (pixelsToLight > 0) {
    leds.fill(leds.Color(255, 255, 255), 0, pixelsToLight);
    ledsD2.fill(ledsD2.Color(255, 255, 255), 0, pixelsToLight);
  }
  leds.show();
  ledsD2.show();

  delay(100); // Wait 100 ms before the next reading
}

