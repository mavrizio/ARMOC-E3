#pragma once
// Creality V4.2.7, STM32F103RET6. Included only by main.cpp.
// STEP and DIR are swapped compared to the V4.2.2 (see Marlin pins_CREALITY_V427.h).

#include <Arduino.h>
#include <HardwareTimer.h>

#define BOARD_HAS_BENCH_IO 1

// The generic variant defaults to USART2, whose TX is PA2: the bed heater.
static_assert(SERIAL_UART_INSTANCE == 1 && PIN_SERIAL_TX == PA9 && PIN_SERIAL_RX == PA10,
              "Serial must be USART1 on PA9/PA10");
static_assert(VECT_TAB_OFFSET == 0x7000, "The application must start after the 28 KB bootloader");

// The generic variant runs from the internal oscillator. Use the 8 MHz crystal
// (72 MHz) and fall back to the internal oscillator (64 MHz) if it does not start.
extern "C" void SystemClock_Config(void) {
    RCC_OscInitTypeDef oscillator = {};
    oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    oscillator.HSEState = RCC_HSE_ON;
    oscillator.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    oscillator.PLL.PLLState = RCC_PLL_ON;
    oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    oscillator.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&oscillator) != HAL_OK) {
        oscillator = {};
        oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI;
        oscillator.HSEState = RCC_HSE_OFF;
        oscillator.HSIState = RCC_HSI_ON;
        oscillator.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
        oscillator.PLL.PLLState = RCC_PLL_ON;
        oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
        oscillator.PLL.PLLMUL = RCC_PLL_MUL16;
        if (HAL_RCC_OscConfig(&oscillator) != HAL_OK) {
            Error_Handler();
        }
    }

    RCC_ClkInitTypeDef clocks = {};
    clocks.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clocks.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clocks.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clocks.APB1CLKDivider = RCC_HCLK_DIV2;
    clocks.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&clocks, FLASH_LATENCY_2) != HAL_OK) {
        Error_Handler();
    }

    // The ADC clock must not exceed 14 MHz.
    RCC_PeriphCLKInitTypeDef peripherals = {};
    peripherals.PeriphClockSelection = RCC_PERIPHCLK_ADC;
    peripherals.AdcClockSelection = RCC_ADCPCLK2_DIV6;
    if (HAL_RCCEx_PeriphCLKConfig(&peripherals) != HAL_OK) {
        Error_Handler();
    }
}

namespace board {
constexpr uint8_t motorEnable = PC3;  // Active low, shared by all four drivers.
constexpr uint8_t encoderA = PB10;
constexpr uint8_t encoderB = PB14;
constexpr uint8_t encoderButton = PB2;
constexpr uint8_t lcdClock = PB13;
constexpr uint8_t lcdData = PB15;
constexpr uint8_t lcdSelect = PB12;
constexpr uint8_t hotend = PA1;
constexpr uint8_t bed = PA2;
constexpr uint8_t fan = PA0;
constexpr uint8_t beeper = PC6;
constexpr uint8_t servoPin = PB0;
constexpr uint8_t telemetryRx = PB11;
constexpr uint8_t hotendThermistor = PC5;
constexpr uint8_t bedThermistor = PC4;
constexpr Axis axes[] = {
    {"X", PB9, PC2, motorEnable},
    {"Y", PB7, PB8, motorEnable},
    {"Z", PB5, PB6, motorEnable},
    {"E0", PB3, PB4, motorEnable},
};

struct Input {
    const char* name;
    uint8_t pin;
};
constexpr Input inputs[] = {{"X", PA5}, {"Y", PA6}, {"Z", PA7}, {"PA4", PA4}, {"PB1", PB1}};
constexpr uint8_t inputCount = sizeof(inputs) / sizeof(inputs[0]);

inline void output(uint8_t pin, uint8_t initialLevel) {
    // Needs the GPIO clock already on, so the level is set before the pin drives.
    digitalWrite(pin, initialLevel ? HIGH : LOW);
    pinMode(pin, OUTPUT);
}

inline void safeState() {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    output(hotend, LOW);
    output(bed, LOW);
    output(fan, LOW);
    output(motorEnable, HIGH);
    // PB3 and PB4 are JTAG pins after reset. Release them and keep SWD.
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_AFIO_REMAP_SWJ_NOJTAG();
    for (const Axis& axis : axes) {
        output(axis.step, LOW);
        output(axis.direction, LOW);
    }
    output(beeper, LOW);
    output(servoPin, LOW);
}

inline uint8_t readEncoder() {
    // Sample both channels together: A on bit 1, B on bit 0.
    const uint32_t port = GPIOB->IDR;
    return ((port >> 10) & 1) << 1 | ((port >> 14) & 1);
}

inline int8_t takeAndClear(volatile int8_t& counter) {
    const uint32_t interrupts = __get_PRIMASK();
    __disable_irq();
    const int8_t value = counter;
    counter = 0;
    __set_PRIMASK(interrupts);
    return value;
}

// ---- Inputs ----

inline void beginInputs() {
    for (const Input& input : inputs) {
        pinMode(input.pin, INPUT_PULLUP);
    }
    analogReadResolution(12);
}

inline uint8_t readInputs() {
    // One bit per input, set when the input is closed to ground.
    uint8_t closed = 0;
    for (uint8_t i = 0; i < inputCount; ++i) {
        closed |= (digitalRead(inputs[i].pin) == LOW) << i;
    }
    return closed;
}

// ---- Servo: TIM3 channel 3 on PB0 ----

constexpr uint16_t servoMin = 1000;
constexpr uint16_t servoMax = 2000;
constexpr uint16_t servoCenter = 1500;
constexpr uint16_t servoStep = 50;

inline void writeServo(uint16_t microseconds) {
    // The compare register is buffered: pulses are never cut short, and zero
    // leaves the output low.
    static HardwareTimer* timer = nullptr;
    if (!timer) {
        if (!microseconds) {
            return;
        }
        timer = new HardwareTimer(TIM3);
        // Plain PB_0 means TIM1 in the core pin map: ALT1 is TIM3 channel 3. A
        // mismatch ends in Error_Handler(), which hangs the firmware.
        timer->setMode(3, TIMER_OUTPUT_COMPARE_PWM1, PB_0_ALT1);
        timer->setOverflow(20000, MICROSEC_FORMAT);
        timer->setCaptureCompare(3, microseconds, MICROSEC_COMPARE_FORMAT);
        timer->resume();
        return;
    }
    timer->setCaptureCompare(3, microseconds, MICROSEC_COMPARE_FORMAT);
}

// ---- Telemetry: USART3, receive only ----

// The Arduino core requires a TX pin, which on USART3 is encoder channel A.
// Drive the peripheral directly with the transmitter off; the DMA keeps
// receiving while the display is refreshed.
constexpr uint16_t telemetrySize = 2048;
volatile uint8_t telemetryBuffer[telemetrySize];

inline void beginTelemetry() {
    pinMode(telemetryRx, INPUT_PULLUP);
    __HAL_RCC_USART3_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    DMA1_Channel3->CCR = 0;
    DMA1_Channel3->CPAR = reinterpret_cast<uint32_t>(&USART3->DR);
    DMA1_Channel3->CMAR = reinterpret_cast<uint32_t>(telemetryBuffer);
    DMA1_Channel3->CNDTR = telemetrySize;
    DMA1_Channel3->CCR = DMA_CCR_MINC | DMA_CCR_CIRC | DMA_CCR_EN;
    USART3->CR1 = 0;
    USART3->CR2 = 0;
    USART3->CR3 = USART_CR3_DMAR;
    USART3->BRR = (HAL_RCC_GetPCLK1Freq() + 115200 / 2) / 115200;
    USART3->CR1 = USART_CR1_UE | USART_CR1_RE;
}

inline int readTelemetry() {
    static uint16_t tail = 0;
    const uint16_t head = (telemetrySize - DMA1_Channel3->CNDTR) % telemetrySize;
    if (tail == head) {
        return -1;
    }
    const uint8_t value = telemetryBuffer[tail];
    tail = (tail + 1) % telemetrySize;
    return value;
}

// ---- Boot report ----

inline const char* resetCause(uint32_t flags) {
    // A power-on also sets the pin flag, so the pin comes last.
    if (flags & RCC_CSR_LPWRRSTF) return "basso consumo";
    if (flags & RCC_CSR_WWDGRSTF) return "watchdog a finestra";
    if (flags & RCC_CSR_IWDGRSTF) return "watchdog";
    if (flags & RCC_CSR_SFTRSTF) return "software";
    if (flags & RCC_CSR_PORRSTF) return "accensione";
    if (flags & RCC_CSR_PINRSTF) return "pin di reset";
    return "sconosciuta (azzerata dal bootloader?)";
}

inline void printBanner() {
    // Keep the flags of the first call, at boot: the report can be repeated.
    static uint32_t flags = 0;
    static bool saved = false;
    if (!saved) {
        flags = RCC->CSR;
        __HAL_RCC_CLEAR_RESET_FLAGS();
        saved = true;
    }
    const bool crystal = RCC->CFGR & RCC_CFGR_PLLSRC;
    Serial.println();
    Serial.println("ARMOC-E3 v" FIRMWARE_VERSION " | ? per aiuto");
    Serial.println("Scheda: Creality V4.2.7");
    Serial.print("Flash: ");
    Serial.print(*reinterpret_cast<const volatile uint16_t*>(0x1FFFF7E0));
    Serial.println(" KB");
    Serial.print("Clock: ");
    Serial.print(SystemCoreClock / 1000000);
    Serial.println(crystal ? " MHz, quarzo" : " MHz, ATTENZIONE: quarzo non partito, uso l'oscillatore interno");
    Serial.print("Ultimo reset: ");
    Serial.print(resetCause(flags));
    Serial.print(" (RCC_CSR 0x");
    Serial.print(flags, HEX);
    Serial.println(")");
}
}  // namespace board
