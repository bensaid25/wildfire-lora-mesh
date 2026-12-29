#pragma once
// Wiring (ESP32 DevKit). SPI: SCK 18, MISO 19, MOSI 23.
constexpr int PIN_LORA_SS = 5;
constexpr int PIN_LORA_RST = 14;
constexpr int PIN_LORA_DIO0 = 26;
constexpr int PIN_SMOKE = 34;  // MQ-2 analog output, through a divider to stay under 3.3 V
constexpr int PIN_FLAME = 27;  // IR flame sensor, active LOW

// Radio: use the band your local regulations allow.
constexpr long LORA_FREQUENCY = 433E6;
constexpr uint8_t LORA_SYNC_WORD = 0x34;

constexpr uint8_t INITIAL_TTL = 5;
constexpr int SLEEP_NORMAL_S = 60;
constexpr int SLEEP_WARNING_S = 10;
constexpr float TEMP_WARNING_C = 50.0f;
constexpr int SMOKE_WARNING = 1800;  // raw ADC value, calibrate on site
