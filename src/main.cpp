#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include "Gesture.h"

constexpr uint8_t LED_PIN = 6;
constexpr uint8_t LED_COUNT = 30;

Adafruit_NeoPixel led(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
uint8_t litPixelCount = 0;
paj7620 paj7620Sensor;
pag7660 pag7660Sensor;
pag7660 pag7660SensorAlt(GESTURE_COMBINED_MODE, true);

enum class SensorType : uint8_t {
    None,
    PAJ7620,
    PAG7660
};

SensorType activeSensor = SensorType::None;
pag7660 *activePag7660 = nullptr;

void setLitPixelCount(uint8_t count) {
    litPixelCount = count > LED_COUNT ? LED_COUNT : count;
    for (uint8_t pixel = 0; pixel < LED_COUNT; ++pixel) {
        led.setPixelColor(pixel, pixel < litPixelCount ? led.Color(255, 255, 255) : 0);
    }
    led.show();
}

void reportPixelCount(const char *gestureName) {
    Serial.print(gestureName);
    Serial.print(" detected - pixels on: ");
    Serial.println(litPixelCount);
}

bool hasI2CDevice(uint8_t address) {
    Wire.beginTransmission(address);
    return Wire.endTransmission() == 0;
}

void setup() {
    led.begin();
    led.setBrightness(40);
    setLitPixelCount(0);

    Serial.begin(9600);
    randomSeed(analogRead(A0) ^ micros());

    Wire.begin();
    bool foundI2CDevice = false;
    for (uint8_t address = 0x08; address <= 0x77; ++address) {
        if (hasI2CDevice(address)) {
            foundI2CDevice = true;
            Serial.print("I2C device found at 0x");
            Serial.println(address, HEX);
        }
    }

    if (hasI2CDevice(0x73)) {
        if (paj7620Sensor.init()) {
            activeSensor = SensorType::PAJ7620;
            Serial.println("PAJ7620 initialization successful");
        } else {
            Serial.println("PAJ7620 found at 0x73, but initialization failed");
        }
    } else if (hasI2CDevice(0x68)) {
        if (pag7660Sensor.init()) {
            activeSensor = SensorType::PAG7660;
            activePag7660 = &pag7660Sensor;
            Serial.println("PAG7660 initialization successful");
        } else {
            Serial.println("PAG7660 found at 0x68, but initialization failed");
        }
    } else if (hasI2CDevice(0x60)) {
        if (pag7660SensorAlt.init()) {
            activeSensor = SensorType::PAG7660;
            activePag7660 = &pag7660SensorAlt;
            Serial.println("PAG7660 initialization successful at 0x60");
        } else {
            Serial.println("PAG7660 found at 0x60, but initialization failed");
        }
    } else if (!foundI2CDevice) {
        Serial.println("No I2C devices found. Check sensor power, SDA and SCL.");
    } else {
        Serial.println("No supported gesture sensor found (expected 0x73, 0x68 or 0x60).");
    }
}

void loop() {
    if (activeSensor == SensorType::PAJ7620) {
        paj7620_gesture_t gesture;
        if (!paj7620Sensor.getResult(gesture)) {
            return;
        }

        if (gesture == UP) {
            if (litPixelCount == 0) {
                setLitPixelCount(1);
            }
            reportPixelCount("UP");
        } else if (gesture == LEFT) {
            Serial.println("LEFT detected");
        } else if (gesture == RIGHT) {
            Serial.println("RIGHT detected");
        } else if (gesture == PUSH) {
            const uint8_t requestedDecrease = random(1, 10);
            const uint8_t actualDecrease = requestedDecrease < litPixelCount
                ? requestedDecrease
                : litPixelCount;
            setLitPixelCount(litPixelCount - actualDecrease);
            Serial.print("PUSH turned off ");
            Serial.print(actualDecrease);
            Serial.print(" pixels - pixels on: ");
            Serial.println(litPixelCount);
        } else if (gesture == POLL) {
            const uint8_t requestedIncrease = random(1, 10);
            const uint8_t availablePixels = LED_COUNT - litPixelCount;
            const uint8_t actualIncrease = requestedIncrease < availablePixels
                ? requestedIncrease
                : availablePixels;
            setLitPixelCount(litPixelCount + actualIncrease);
            Serial.print("POLL added ");
            Serial.print(actualIncrease);
            Serial.print(" pixels - pixels on: ");
            Serial.println(litPixelCount);
        } else if (gesture == CLOCKWISE) {
            Serial.println("CLOCKWISE detected");
        } else if (gesture == ANTI_CLOCKWISE) {
            Serial.println("ANTI-CLOCKWISE detected");
        } else if (gesture == WAVE) {
            Serial.println("WAVE detected");
        }
    } else if (activeSensor == SensorType::PAG7660) {
        pag7660_gesture_t gesture;
        if (!activePag7660->getResult(gesture)) {
            return;
        }

        if (gesture.type == 9) {
            if (litPixelCount == 0) {
                setLitPixelCount(1);
            }
            reportPixelCount("Swipe right");
        } else if (gesture.type == 8) {
            setLitPixelCount(0);
            reportPixelCount("Swipe left");
        }
    }
}
