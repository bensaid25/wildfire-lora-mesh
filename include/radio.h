#pragma once
#include <Arduino.h>
#include <LoRa.h>
#include "config.h"

inline void radioBegin() {
    LoRa.setPins(PIN_LORA_SS, PIN_LORA_RST, PIN_LORA_DIO0);
    while (!LoRa.begin(LORA_FREQUENCY)) {
        Serial.println("LoRa init failed, retrying");
        delay(1000);
    }
    LoRa.setSyncWord(LORA_SYNC_WORD);
    LoRa.enableCrc();
}

inline void radioSend(const uint8_t* data, size_t len) {
    LoRa.beginPacket();
    LoRa.write(data, len);
    LoRa.endPacket();
}

// Returns true when a packet of exactly len bytes has been read.
inline bool radioReceive(uint8_t* data, size_t len) {
    int size = LoRa.parsePacket();
    if (size <= 0) return false;
    if (static_cast<size_t>(size) != len) {
        while (LoRa.available()) LoRa.read();
        return false;
    }
    for (size_t i = 0; i < len; ++i) data[i] = LoRa.read();
    return true;
}
