// Receives LoRa packets and forwards them to the Raspberry Pi as hex lines over USB.
#include "packet.h"
#include "radio.h"

void setup() {
    Serial.begin(115200);
    radioBegin();
}

void loop() {
    uint8_t p[PACKET_SIZE];
    if (!radioReceive(p, PACKET_SIZE)) return;
    for (uint8_t b : p) Serial.printf("%02x", b);
    Serial.println();
}
