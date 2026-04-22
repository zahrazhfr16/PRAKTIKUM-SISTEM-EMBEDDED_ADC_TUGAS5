/*
 * STM32F103C8T6 ADC dengan Polling Mode
 * Output serial via FTDI menggunakan Serial1
 *
 * KONFIGURASI GPIO:
 * PA0  : ADC_IN0 (Potensiometer)
 * PA1  : ADC_IN1 (LDR)
 * PB12 : LED Output Eksternal
 *
 * KONFIGURASI FTDI:
 * FTDI TX -> PA10 (RX1)
 * FTDI RX -> PA9  (TX1)
 * GND     -> GND
 */

#include <Arduino.h>

// ===== KONFIGURASI PIN =====
#define POTENSIOMETER_PIN  PA0
#define LDR_PIN            PA1
#define LED_EXTERNAL       PB12

// ===== VARIABEL ADC =====
#define ADC_MAX_VALUE      4095
#define ADC_BITS           12
#define POT_THRESHOLD      2048
#define LDR_THRESHOLD      2000

uint16_t potValue         = 0;
uint16_t potValueSmoothed = 2048;
uint16_t ldrValue         = 0;
uint16_t ldrValueSmoothed = 2000;
uint8_t smoothingFactor   = 8;

uint32_t loopCounter      = 0;

// ===== DEKLARASI FUNGSI =====
void setupGPIO();
void setupADC();
uint16_t readADCPolling(uint8_t pin, uint8_t samples);
void controlLED(uint16_t potVal, uint16_t ldrVal);

void setup() {
    // Serial1 = USART1
    // TX1 = PA9, RX1 = PA10
    Serial1.begin(115200);
    delay(2000);

    Serial1.println("\n\n================================");
    Serial1.println("ADC POLLING MODE - STM32F103C8T6");
    Serial1.println("LED: PB12 | POT: PA0 | LDR: PA1");
    Serial1.println("SERIAL MONITOR via FTDI (Serial1)");
    Serial1.println("================================\n");

    setupGPIO();
    setupADC();

    Serial1.println("\n[SYSTEM] Setup selesai. Membaca sensor...\n");
    Serial1.println("Loop | POT_RAW | POT_SM  | LDR_RAW | LDR_SM  | LED_STATE");
    Serial1.println("-----|---------|---------|---------|---------|----------");
}

void loop() {
    loopCounter++;

    // ===== BACA ADC dengan POLLING MODE =====
    potValue = readADCPolling(POTENSIOMETER_PIN, 8);
    ldrValue = readADCPolling(LDR_PIN, 8);

    // ===== SMOOTHING =====
    potValueSmoothed = (potValueSmoothed * (smoothingFactor - 1) + potValue) / smoothingFactor;
    ldrValueSmoothed = (ldrValueSmoothed * (smoothingFactor - 1) + ldrValue) / smoothingFactor;

    // ===== KONTROL LED =====
    controlLED(potValueSmoothed, ldrValueSmoothed);

    // ===== SERIAL OUTPUT =====
    const char* ledState = (digitalRead(LED_EXTERNAL) == HIGH) ? "ON" : "OFF";

    Serial1.print(loopCounter);
    Serial1.print(" | ");
    Serial1.print(potValue);
    Serial1.print(" | ");
    Serial1.print(potValueSmoothed);
    Serial1.print(" | ");
    Serial1.print(ldrValue);
    Serial1.print(" | ");
    Serial1.print(ldrValueSmoothed);
    Serial1.print(" | ");
    Serial1.println(ledState);

    delay(250);
}

// ===== FUNGSI SETUP GPIO =====
void setupGPIO() {
    Serial1.println("[GPIO] Konfigurasi pin...");

    pinMode(LED_EXTERNAL, OUTPUT);
    digitalWrite(LED_EXTERNAL, LOW);
    delay(100);

    Serial1.println("[GPIO] Test LED: Menyalakan LED selama 1 detik...");
    digitalWrite(LED_EXTERNAL, HIGH);
    delay(1000);
    digitalWrite(LED_EXTERNAL, LOW);
    delay(500);

    Serial1.println("[GPIO] PB12 (LED Eksternal) .............. OK");
    Serial1.println("[GPIO] Mode: OUTPUT, Status: READY");
    Serial1.println();
}

// ===== FUNGSI SETUP ADC =====
void setupADC() {
    Serial1.println("[ADC] Konfigurasi ADC...");

    analogReadResolution(ADC_BITS);

    pinMode(POTENSIOMETER_PIN, INPUT_ANALOG);
    pinMode(LDR_PIN, INPUT_ANALOG);

    Serial1.println("[ADC] Test reading...");
    delay(100);

    uint16_t testPot = analogRead(POTENSIOMETER_PIN);
    uint16_t testLDR = analogRead(LDR_PIN);

    Serial1.print("[ADC] PA0 (Potensiometer): ");
    Serial1.println(testPot);

    Serial1.print("[ADC] PA1 (LDR): ");
    Serial1.println(testLDR);

    Serial1.println("[ADC] PA0 (Potensiometer) ............... OK");
    Serial1.println("[ADC] PA1 (LDR) ......................... OK");
    Serial1.println("[ADC] Resolution: 12-bit (0-4095)");
    Serial1.println("[ADC] Mode: Polling (Non-interrupt)");
    Serial1.println("[ADC] Smoothing Factor: 8x");
    Serial1.println();
}

// ===== FUNGSI BACA ADC dengan POLLING =====
uint16_t readADCPolling(uint8_t pin, uint8_t samples) {
    uint32_t sum = 0;

    for (uint8_t i = 0; i < samples; i++) {
        sum += analogRead(pin);
        delayMicroseconds(10);
    }

    return (uint16_t)(sum / samples);
}

// ===== FUNGSI KONTROL LED =====
void controlLED(uint16_t potVal, uint16_t ldrVal) {
    if (potVal > POT_THRESHOLD) {
        digitalWrite(LED_EXTERNAL, HIGH);
    } else {
        digitalWrite(LED_EXTERNAL, LOW);
    }
}