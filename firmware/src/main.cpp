#include <Arduino.h>
#include <U8g2lib.h>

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
constexpr uint16_t jogPulses = 160;
constexpr uint16_t pulseHalfPeriodUs = 1000;

constexpr Axis axes[] = {
    {"X", 15, 21, sharedEnable},
    {"Y", 22, 23, sharedEnable},
    {"Z", 3, 2, zEnable},
    {"E0", 1, 0, sharedEnable},
};
constexpr uint8_t axisCount = sizeof(axes) / sizeof(axes[0]);

U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, 30, 17, 28);
uint8_t selected = 0;
uint8_t previousEncoder;
int8_t encoderDelta = 0;
bool previousButton = false;
bool button = false;
unsigned long buttonChangedAt = 0;
const char* status = "Pronto";
bool redraw = true;

void output(uint8_t pin, uint8_t initialLevel) {
    digitalWrite(pin, initialLevel);
    pinMode(pin, OUTPUT);
}

uint8_t readEncoder() {
    return (digitalRead(encoderA) << 1) | digitalRead(encoderB);
}

void pollPanel() {
    constexpr int8_t transitions[] = {
        0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0,
    };
    const uint8_t encoder = readEncoder();
    if ((encoder ^ previousEncoder) == 3) {
        encoderDelta = 0;
    }
    encoderDelta += transitions[(previousEncoder << 2) | encoder];
    previousEncoder = encoder;
    if (encoderDelta == 4 || encoderDelta == -4) {
        selected = (selected + axisCount + (encoderDelta > 0 ? 1 : -1)) % axisCount;
        encoderDelta = 0;
        status = "Encoder OK";
        redraw = true;
    }

    const bool reading = digitalRead(encoderButton) == LOW;
    if (reading != previousButton) {
        previousButton = reading;
        buttonChangedAt = millis();
    }
    if (reading != button && millis() - buttonChangedAt >= 25) {
        button = reading;
        status = button ? "Click OK" : "Rilascio OK";
        redraw = true;
    }
}

void showPanel() {
    lcd.clearBuffer();
    lcd.setFont(u8g2_font_6x10_tf);
    lcd.drawStr(0, 11, "ARMOC-E3  v0.1.0");
    lcd.drawStr(0, 26, "Canale:");
    lcd.drawStr(48, 26, axes[selected].name);
    lcd.drawStr(0, 41, status);
    lcd.drawStr(0, 58, "USB: 1-4 / + / -");
    lcd.sendBuffer();
    redraw = false;
}

void jog(const Axis& axis, bool forward) {
    digitalWrite(axis.direction, forward ? HIGH : LOW);
    digitalWrite(axis.enable, LOW);
    delay(2);
    for (uint16_t pulse = 0; pulse < jogPulses; ++pulse) {
        digitalWrite(axis.step, HIGH);
        delayMicroseconds(pulseHalfPeriodUs);
        digitalWrite(axis.step, LOW);
        delayMicroseconds(pulseHalfPeriodUs);
    }
    digitalWrite(axis.enable, HIGH);

    // Discard input buffered during a jog, including key repeats.
    while (Serial.available()) {
        Serial.read();
    }
    previousEncoder = readEncoder();
    encoderDelta = 0;
    status = forward ? "Test + eseguito" : "Test - eseguito";
    redraw = true;
    Serial.print(axis.name);
    Serial.println(forward ? F(" +160 impulsi inviati") : F(" -160 impulsi inviati"));
}

void handleCommand(int command) {
    if (command >= '1' && command <= '4') {
        selected = command - '1';
        status = "Canale da USB";
        redraw = true;
        Serial.println(axes[selected].name);
    } else if (command == '+' || command == '-') {
        jog(axes[selected], command == '+');
    } else if (command == '?') {
        Serial.println(F("1=X 2=Y 3=Z 4=E0 | +/-: 160 impulsi | ?: aiuto"));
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
        output(pin, LOW);  // Fan, bed, hotend, beeper.
    }

    pinMode(encoderA, INPUT_PULLUP);
    pinMode(encoderB, INPUT_PULLUP);
    pinMode(encoderButton, INPUT_PULLUP);
    previousEncoder = readEncoder();
    Serial.begin(115200);
    Serial.println(F("ARMOC-E3 v0.1.0 | ? per aiuto"));
    lcd.begin();
}

void loop() {
    pollPanel();
    if (Serial.available()) {
        handleCommand(Serial.read());
    }
    if (redraw) {
        showPanel();
    }
}
