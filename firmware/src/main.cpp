#include <Arduino.h>
#include <U8g2lib.h>

#define FIRMWARE_VERSION "0.4.2"

struct Axis {
    const char* name;
    uint8_t step;
    uint8_t direction;
    uint8_t enable;
};

#if defined(BOARD_CREALITY_V427)
#include "board_v427.h"
#else
#include "board_v115.h"
#endif

namespace {
using board::axes;
constexpr uint8_t axisCount = sizeof(axes) / sizeof(axes[0]);

enum Item : uint8_t { Pulses, Turns, PulsesPerTurn, Speed, Forward, Reverse, Back };
const char* const labels[] = {"Impulsi", "Giri", "Imp/giro", "Imp/s", "Avvia +", "Avvia -", "Indietro"};

U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, board::lcdClock, board::lcdData, board::lcdSelect);
uint8_t selected = 0;  // Axis used by the motion commands.
uint8_t cursor = 0;    // Highlighted entry of the main list.
uint8_t item = Pulses;
#if BOARD_HAS_BENCH_IO
enum Screen : uint8_t { MainList, MotionMenu, InputScreen, ServoMenu };
enum ListEntry : uint8_t { InputEntry = axisCount, HoldEntry, ServoEntry, listCount };
enum ServoItem : uint8_t { ServoToggle, ServoPulse, ServoBack };
uint8_t servoItem = ServoToggle;
bool hold = false;
bool servoOn = false;
uint16_t servoPulse = board::servoCenter;
uint8_t shownInputs = 0;
unsigned long inputsShownAt = 0;
char telemetryLine[81];
uint8_t telemetryLength = 0;
bool telemetryReady = false;
#else
enum Screen : uint8_t { MainList, MotionMenu };
constexpr uint8_t listCount = axisCount;
constexpr bool hold = false;
#endif
Screen screen = MainList;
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

void onEncoderEdge() {
    constexpr int8_t transitions[] = {
        0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0,
    };
    const uint8_t current = board::readEncoder();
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

#if BOARD_HAS_BENCH_IO
void printInputs() {
    const uint8_t closed = board::readInputs();
    for (uint8_t i = 0; i < board::inputCount; ++i) {
        Serial.print(board::inputs[i].name);
        Serial.print(closed >> i & 1 ? "=chiuso " : "=aperto ");
    }
    Serial.print("| TH=");
    Serial.print(analogRead(board::hotendThermistor));
    Serial.print(" TB=");
    Serial.println(analogRead(board::bedThermistor));
}

void setHold(bool on) {
    // The enable line is shared: this powers every connected motor.
    hold = on;
    digitalWrite(board::motorEnable, on ? LOW : HIGH);
    Serial.println(on ? "Tenuta ATTIVA: tutti i motori alimentati" : "Tenuta spenta: motori liberi");
    redraw = true;
}

void printServo() {
    if (servoOn) {
        Serial.print("Servo attivo, us ");
        Serial.println(servoPulse);
    } else {
        Serial.println("Servo spento");
    }
}

void setServo(bool on) {
    servoOn = on;
    servoPulse = board::servoCenter;
    board::writeServo(on ? servoPulse : 0);
    printServo();
    redraw = true;
}

void moveServo(int steps) {
    if (servoOn) {
        servoPulse = constrain(static_cast<int>(servoPulse) + steps * static_cast<int>(board::servoStep),
                               static_cast<int>(board::servoMin), static_cast<int>(board::servoMax));
        board::writeServo(servoPulse);
        redraw = true;
    }
    printServo();
}

// Echo each line received on PB11 without ever blocking on the USB port.
void serviceTelemetry() {
    while (!telemetryReady) {
        const int value = board::readTelemetry();
        if (value < 0) {
            return;
        }
        if (value == '\n') {
            telemetryReady = telemetryLength > 0;
        } else if (value != '\r') {
            telemetryLine[telemetryLength++] = value >= ' ' && value < 127 ? value : '.';
            telemetryReady = telemetryLength == sizeof(telemetryLine) - 1;
        }
    }
    if (Serial.availableForWrite() < telemetryLength + 8) {
        return;
    }
    telemetryLine[telemetryLength] = 0;
    Serial.print("PB11> ");
    Serial.println(telemetryLine);
    telemetryLength = 0;
    telemetryReady = false;
}

void drawHold(uint8_t top) {
    if (hold) {
        lcd.drawBox(91, top, 37, 11);
        lcd.setDrawColor(0);
        lcd.drawStr(92, top + 9, "TENUTA");
        lcd.setDrawColor(1);
    }
}

void drawInputs() {
    const uint8_t closed = board::readInputs();
    lcd.drawStr(0, 10, "Ingressi");
    for (uint8_t i = 0; i < board::inputCount; ++i) {
        const uint8_t x = i < 3 ? 0 : 60;
        const uint8_t y = 23 + (i % 3) * 12;
        lcd.drawStr(x, y, board::inputs[i].name);
        lcd.drawStr(x + (i < 3 ? 10 : 24), y, closed >> i & 1 ? "chiuso" : "aperto");
    }
    char line[22];
    snprintf(line, sizeof(line), "TH %4d  TB %4d", static_cast<int>(analogRead(board::hotendThermistor)),
             static_cast<int>(analogRead(board::bedThermistor)));
    lcd.drawStr(0, 61, line);
    shownInputs = closed;
    inputsShownAt = millis();
}

void drawServo() {
    lcd.drawStr(0, 10, editing ? "Modifica" : "Servo PB0");
    for (uint8_t row = 0; row <= ServoBack; ++row) {
        const uint8_t top = 15 + row * 12;
        if (row == servoItem) {
            lcd.drawBox(0, top, 128, 11);
            lcd.setDrawColor(0);
        }
        char line[22];
        if (row == ServoToggle) {
            snprintf(line, sizeof(line), "Impulsi: %s", servoOn ? "ATTIVI" : "spenti");
        } else if (row == ServoPulse) {
            snprintf(line, sizeof(line), "Durata: %u us", static_cast<unsigned>(servoPulse));
        } else {
            snprintf(line, sizeof(line), "Indietro");
        }
        lcd.drawStr(3, top + 8, line);
        lcd.setDrawColor(1);
    }
    lcd.drawStr(0, 62, editing ? "Premi per confermare" : "");
}
#endif

void drawList() {
    lcd.drawStr(0, 10, "ARMOC-E3 v" FIRMWARE_VERSION);
    const uint8_t first = cursor < 4 ? 0 : cursor - 3;
    for (uint8_t row = 0; row < 4; ++row) {
        const uint8_t entry = first + row;
        const uint8_t top = 14 + row * 12;
        if (entry == cursor) {
            lcd.drawBox(0, top, 128, 11);
            lcd.setDrawColor(0);
        }
        if (entry < axisCount) {
            lcd.drawStr(5, top + 8, axes[entry].name);
        }
#if BOARD_HAS_BENCH_IO
        else if (entry == InputEntry) {
            lcd.drawStr(5, top + 8, "Ingressi");
        } else if (entry == HoldEntry) {
            lcd.drawStr(5, top + 8, hold ? "Tenuta: ATTIVA" : "Tenuta: spenta");
        } else {
            lcd.drawStr(5, top + 8, servoOn ? "Servo: ATTIVO" : "Servo: spento");
        }
#endif
        lcd.setDrawColor(1);
    }
}

void showPanel() {
    lcd.clearBuffer();
    lcd.setFont(u8g2_font_6x10_tf);
    if (runningAxis) {
        lcd.drawStr(0, 10, "Movimento in corso");
        lcd.drawStr(0, 30, runningAxis->name);
        lcd.drawStr(20, 30, forwardDirection ? "+" : "-");
        lcd.drawStr(0, 58, "Premi per fermare");
    } else if (screen == MainList) {
        drawList();
#if BOARD_HAS_BENCH_IO
    } else if (screen == InputScreen) {
        drawInputs();
    } else if (screen == ServoMenu) {
        drawServo();
#endif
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
#if BOARD_HAS_BENCH_IO
    drawHold(runningAxis ? 21 : 1);
#endif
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
    digitalWrite(runningAxis->enable, hold ? LOW : HIGH);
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
    if (screen == MainList) {
        cursor = constrain(cursor + detents, 0, listCount - 1);
        if (cursor < axisCount) {
            selected = cursor;
        }
#if BOARD_HAS_BENCH_IO
    } else if (screen == InputScreen) {
        return;
    } else if (screen == ServoMenu) {
        if (editing) {
            moveServo(detents);
        } else {
            servoItem = constrain(servoItem + detents, 0, static_cast<int>(ServoBack));
        }
#endif
    } else if (!editing) {
        item = constrain(item + detents, 0, static_cast<int>(Back));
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
#if BOARD_HAS_BENCH_IO
    } else if (screen == MainList && cursor == InputEntry) {
        screen = InputScreen;
    } else if (screen == MainList && cursor == HoldEntry) {
        setHold(!hold);
    } else if (screen == MainList && cursor == ServoEntry) {
        screen = ServoMenu;
        servoItem = ServoToggle;
    } else if (screen == InputScreen) {
        screen = MainList;
    } else if (screen == ServoMenu) {
        if (servoItem == ServoToggle) {
            setServo(!servoOn);
        } else if (servoItem == ServoPulse) {
            editing = !editing && servoOn;
        } else {
            screen = MainList;
        }
#endif
    } else if (screen == MainList) {
        screen = MotionMenu;
        item = Pulses;
        status = "Scegli una voce";
    } else if (item <= Speed) {
        editing = !editing;
        if (!editing && (item == Pulses || item == Turns)) {
            useTurns = item == Turns;
        }
    } else if (item == Back) {
        screen = MainList;
    } else {
        const uint32_t count = useTurns ? (static_cast<uint32_t>(tenthsOfTurn) * pulsesPerTurn + 5) / 10 : pulses;
        startMove(count, speed, item == Forward);
        return;
    }
    redraw = true;
}

void pollPanel() {
    const int8_t detents = board::takeAndClear(pendingDetents);
    if (detents && !runningAxis) {
        rotatePanel(detents);
    }
    const bool reading = digitalRead(board::encoderButton) == LOW;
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
        selected = cursor = command - '1';
        screen = MainList;
        editing = false;
        redraw = true;
        Serial.println(axes[selected].name);
    } else if (command == '+' || command == '-') {
        startMove(160, 500, command == '+');
    } else if (command == '?') {
        Serial.println(F("1=X 2=Y 3=Z 4=E0 | +/-: 160 impulsi | !: stop | ?: aiuto"));
#if BOARD_HAS_BENCH_IO
        Serial.println("i: ingressi | h: tenuta | s: servo | < >: servo -/+ 50 us | v: versione");
    } else if (command == 'v') {
        board::printBanner();
    } else if (command == 'i') {
        printInputs();
    } else if (command == 'h') {
        setHold(!hold);
    } else if (command == 's') {
        editing = false;
        setServo(!servoOn);
    } else if (command == '<' || command == '>') {
        moveServo(command == '>' ? 1 : -1);
#endif
    }
}
}  // namespace

void setup() {
    board::safeState();

    pinMode(board::encoderA, INPUT_PULLUP);
    pinMode(board::encoderB, INPUT_PULLUP);
    pinMode(board::encoderButton, INPUT_PULLUP);
    previousEncoder = board::readEncoder();
    encoderRest = previousEncoder;
    attachInterrupt(digitalPinToInterrupt(board::encoderA), onEncoderEdge, CHANGE);
    attachInterrupt(digitalPinToInterrupt(board::encoderB), onEncoderEdge, CHANGE);
    button = previousButton = digitalRead(board::encoderButton) == LOW;
    Serial.begin(115200);
    board::printBanner();
#if BOARD_HAS_BENCH_IO
    board::beginInputs();
    board::beginTelemetry();
#endif
    lcd.begin();
}

void loop() {
    pollPanel();
    if (Serial.available()) {
        handleCommand(Serial.read());
    }
#if BOARD_HAS_BENCH_IO
    serviceTelemetry();
    if (screen == InputScreen &&
        (board::readInputs() != shownInputs || millis() - inputsShownAt >= 300)) {
        redraw = true;
    }
#endif
    if (runningAxis) {
        serviceMotion();
    } else if (redraw) {
        showPanel();
    }
}
