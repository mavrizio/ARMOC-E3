#include <Arduino.h>
#include <U8g2lib.h>
#include <util/atomic.h>

namespace {
struct Axis {
    const char* name;
    uint8_t step;
    uint8_t direction;
    uint8_t enable;
};

constexpr uint8_t sharedEnable = 14;
constexpr uint8_t zEnable = 26;
constexpr uint8_t encoderA = 11;
constexpr uint8_t encoderB = 10;
constexpr uint8_t encoderButton = 16;
constexpr Axis axes[] = {
    {"X", 15, 21, sharedEnable},
    {"Y", 22, 23, sharedEnable},
    {"Z", 3, 2, zEnable},
    {"E0", 1, 0, sharedEnable},
};
constexpr uint8_t axisCount = sizeof(axes) / sizeof(axes[0]);

enum Item : uint8_t { Pulses, Turns, PulsesPerTurn, Speed, Forward, Reverse, Back };
const char* const labels[] = {"Impulsi", "Giri", "Imp/giro", "Imp/s", "Avvia +", "Avvia -", "Indietro"};

U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, 30, 17, 28);
uint8_t selected = 0;
uint8_t item = Pulses;
bool motionMenu = false;
bool editing = false;
bool useTurns = false;
uint32_t pulses = 160;
uint8_t tenthsOfTurn = 10;
uint16_t pulsesPerTurn = 3200;
uint16_t speed = 500;

uint8_t previousEncoder;
uint8_t encoderRest;
int8_t partialDetent = 0;
volatile int8_t pendingDetents = 0;
bool previousButton = false;
bool button = false;
unsigned long buttonChangedAt = 0;
const char* status = "Pronto";
bool redraw = true;

const Axis* runningAxis = nullptr;
uint32_t remaining = 0;
uint32_t sent = 0;
uint32_t nextPulseAt = 0;
uint16_t targetRate = 0;
bool forwardDirection = true;

void output(uint8_t pin, uint8_t initialLevel) {
    digitalWrite(pin, initialLevel);
    pinMode(pin, OUTPUT);
}

uint8_t readEncoder() {
    // Sanguino D11/D10 are PD3/PD2. Sample both channels together.
    return (PIND >> PD2) & 3;
}

void onEncoderEdge() {
    constexpr int8_t transitions[] = {
        0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0,
    };
    const uint8_t current = readEncoder();
    if ((current ^ previousEncoder) == 3) {
        partialDetent = 0;
    } else {
        partialDetent += transitions[(previousEncoder << 2) | current];
    }
    previousEncoder = current;
    // A bounce that returns to the resting state cancels its own edges.
    if (current == encoderRest) {
        if (partialDetent == -4 && pendingDetents < 32) {
            ++pendingDetents;
        } else if (partialDetent == 4 && pendingDetents > -32) {
            --pendingDetents;
        }
        partialDetent = 0;
    }
}

int8_t takeDetents() {
    int8_t detents;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        detents = pendingDetents;
        pendingDetents = 0;
    }
    return detents;
}

void showPanel() {
    lcd.clearBuffer();
    lcd.setFont(u8g2_font_6x10_tf);
    if (runningAxis) {
        lcd.drawStr(0, 10, "Movimento in corso");
        lcd.drawStr(0, 30, runningAxis->name);
        lcd.drawStr(20, 30, forwardDirection ? "+" : "-");
        lcd.drawStr(0, 58, "Premi per fermare");
    } else if (!motionMenu) {
        lcd.drawStr(0, 10, "ARMOC-E3 v0.3.0");
        for (uint8_t row = 0; row < axisCount; ++row) {
            const uint8_t top = 14 + row * 12;
            if (row == selected) {
                lcd.drawBox(0, top, 128, 11);
                lcd.setDrawColor(0);
            }
            lcd.drawStr(5, top + 8, axes[row].name);
            lcd.setDrawColor(1);
        }
    } else {
        lcd.drawStr(0, 10, editing ? "Modifica" : "Movimento");
        lcd.drawStr(72, 10, axes[selected].name);
        const uint8_t first = constrain(static_cast<int>(item) - 1, 0, Back - 2);
        for (uint8_t row = 0; row < 3; ++row) {
            const uint8_t entry = first + row;
            const uint8_t top = 15 + row * 12;
            if (entry == item) {
                lcd.drawBox(0, top, 128, 11);
                lcd.setDrawColor(0);
            }
            lcd.drawStr(3, top + 8, labels[entry]);
            char value[13] = {};
            switch (entry) {
                case Pulses:
                    snprintf(value, sizeof(value), "%lu %c", pulses, useTurns ? ' ' : '*');
                    break;
                case Turns:
                    snprintf(value, sizeof(value), "%u.%u %c", tenthsOfTurn / 10,
                             tenthsOfTurn % 10, useTurns ? '*' : ' ');
                    break;
                case PulsesPerTurn:
                    snprintf(value, sizeof(value), "%u", pulsesPerTurn);
                    break;
                case Speed:
                    snprintf(value, sizeof(value), "%u", speed);
                    break;
            }
            lcd.drawStr(82, top + 8, value);
            lcd.setDrawColor(1);
        }
        lcd.drawStr(0, 62, editing ? "Premi per confermare" : status);
    }
    lcd.sendBuffer();
    redraw = false;
}

void startMove(uint32_t count, uint16_t rate, bool forward) {
    runningAxis = &axes[selected];
    remaining = count;
    sent = 0;
    targetRate = rate;
    forwardDirection = forward;
    showPanel();  // Finish the slow LCD transfer before starting STEP timing.
    digitalWrite(runningAxis->direction, forward ? HIGH : LOW);
    digitalWrite(runningAxis->enable, LOW);
    nextPulseAt = micros() + 2000;
}

void finishMove(bool stopped) {
    digitalWrite(runningAxis->enable, HIGH);
    Serial.print(runningAxis->name);
    Serial.print(forwardDirection ? F(" +") : F(" -"));
    Serial.print(sent);
    Serial.println(stopped ? F(" impulsi, stop") : F(" impulsi inviati"));
    runningAxis = nullptr;
    status = stopped ? "Fermato" : "Completato";
    redraw = true;
}

void serviceMotion() {
    const uint32_t now = micros();
    if (static_cast<int32_t>(now - nextPulseAt) < 0) {
        return;
    }
    if (!remaining) {
        finishMove(false);
        return;
    }

    // Accelerate and brake together with the remaining pulse count.
    const uint32_t rampPulses = min(sent, remaining - 1);
    const uint16_t rate = min(static_cast<uint32_t>(targetRate), 200UL + rampPulses * 5);
    digitalWrite(runningAxis->step, HIGH);
    delayMicroseconds(5);
    digitalWrite(runningAxis->step, LOW);
    ++sent;
    --remaining;
    nextPulseAt = now + 1000000UL / rate;
}

void rotatePanel(int8_t detents) {
    if (!motionMenu) {
        selected = constrain(selected + detents, 0, axisCount - 1);
    } else if (!editing) {
        item = constrain(item + detents, 0, Back);
    } else {
        switch (item) {
            case Pulses:
                pulses = constrain(static_cast<int32_t>(pulses) + 10L * detents, 10L, 50000L);
                break;
            case Turns:
                tenthsOfTurn = constrain(tenthsOfTurn + detents, 1, 50);
                break;
            case PulsesPerTurn:
                pulsesPerTurn = constrain(pulsesPerTurn + 100L * detents, 100L, 12800L);
                break;
            case Speed:
                speed = constrain(speed + 50 * detents, 50, 2000);
                break;
        }
    }
    redraw = true;
}

void pressPanel() {
    if (runningAxis) {
        finishMove(true);
    } else if (!motionMenu) {
        motionMenu = true;
        item = Pulses;
        status = "Scegli una voce";
    } else if (item <= Speed) {
        editing = !editing;
        if (!editing && (item == Pulses || item == Turns)) {
            useTurns = item == Turns;
        }
    } else if (item == Back) {
        motionMenu = false;
    } else {
        const uint32_t count = useTurns ? (static_cast<uint32_t>(tenthsOfTurn) * pulsesPerTurn + 5) / 10 : pulses;
        startMove(count, speed, item == Forward);
        return;
    }
    redraw = true;
}

void pollPanel() {
    const int8_t detents = takeDetents();
    if (detents && !runningAxis) {
        rotatePanel(detents);
    }
    const bool reading = digitalRead(encoderButton) == LOW;
    if (reading != previousButton) {
        previousButton = reading;
        buttonChangedAt = millis();
    }
    if (reading != button && millis() - buttonChangedAt >= 25) {
        button = reading;
        if (button) {
            pressPanel();
        }
    }
}

void handleCommand(int command) {
    if (runningAxis) {
        if (command == '!') {
            finishMove(true);
        }
        return;
    }
    if (command >= '1' && command <= '4') {
        selected = command - '1';
        motionMenu = false;
        editing = false;
        redraw = true;
        Serial.println(axes[selected].name);
    } else if (command == '+' || command == '-') {
        startMove(160, 500, command == '+');
    } else if (command == '?') {
        Serial.println(F("1=X 2=Y 3=Z 4=E0 | +/-: 160 impulsi | !: stop | ?: aiuto"));
    }
}
}  // namespace

void setup() {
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

    pinMode(encoderA, INPUT_PULLUP);
    pinMode(encoderB, INPUT_PULLUP);
    pinMode(encoderButton, INPUT_PULLUP);
    previousEncoder = readEncoder();
    encoderRest = previousEncoder;
    attachInterrupt(digitalPinToInterrupt(encoderA), onEncoderEdge, CHANGE);
    attachInterrupt(digitalPinToInterrupt(encoderB), onEncoderEdge, CHANGE);
    button = previousButton = digitalRead(encoderButton) == LOW;
    Serial.begin(115200);
    Serial.println(F("ARMOC-E3 v0.3.0 | ? per aiuto"));
    lcd.begin();
}

void loop() {
    pollPanel();
    if (Serial.available()) {
        handleCommand(Serial.read());
    }
    if (runningAxis) {
        serviceMotion();
    } else if (redraw) {
        showPanel();
    }
}
