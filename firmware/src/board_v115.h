#pragma once
// Creality V1.1.5, ATmega1284P. Included only by main.cpp.

#include <Arduino.h>
#include <util/atomic.h>

#define BOARD_HAS_BENCH_IO 0

namespace board {
constexpr uint8_t sharedEnable = 14;
constexpr uint8_t zEnable = 26;
constexpr uint8_t encoderA = 11;
constexpr uint8_t encoderB = 10;
constexpr uint8_t encoderButton = 16;
constexpr uint8_t lcdClock = 30;
constexpr uint8_t lcdData = 17;
constexpr uint8_t lcdSelect = 28;
constexpr Axis axes[] = {
    {"X", 15, 21, sharedEnable},
    {"Y", 22, 23, sharedEnable},
    {"Z", 3, 2, zEnable},
    {"E0", 1, 0, sharedEnable},
};

inline void output(uint8_t pin, uint8_t initialLevel) {
    digitalWrite(pin, initialLevel);
    pinMode(pin, OUTPUT);
}

inline void safeState() {
    output(sharedEnable, HIGH);
    output(zEnable, HIGH);
    for (const Axis& axis : axes) {
        output(axis.step, LOW);
        output(axis.direction, LOW);
    }
    constexpr uint8_t inactiveOutputs[] = {4, 12, 13, 27};
    for (uint8_t pin : inactiveOutputs) {
        output(pin, LOW);
    }
}

inline uint8_t readEncoder() {
    // Sanguino D11/D10 are PD3/PD2. Sample both channels together.
    return (PIND >> PD2) & 3;
}

inline int8_t takeAndClear(volatile int8_t& counter) {
    int8_t value;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        value = counter;
        counter = 0;
    }
    return value;
}

inline void printBanner() {
    Serial.println(F("ARMOC-E3 v" FIRMWARE_VERSION " | ? per aiuto"));
}
}  // namespace board
