#include "packet.h"
#include "radio.h"

struct Seen { uint16_t source; uint32_t sequence; };
constexpr size_t CACHE_SIZE = 64;
Seen cache[CACHE_SIZE] = {};
size_t next = 0;

bool alreadySeen(uint16_t source, uint32_t sequence) {
    for (const Seen& s : cache)
        if (s.source == source && s.sequence == sequence) return true;
    cache[next] = {source, sequence};
    next = (next + 1) % CACHE_SIZE;
    return false;
}

void setup() {
    Serial.begin(115200);
    radioBegin();
}

void loop() {
    uint8_t p[PACKET_SIZE];
    if (!radioReceive(p, PACKET_SIZE) || p[0] != PROTOCOL_VERSION) return;
    if (alreadySeen(packetSource(p), packetSequence(p)) || p[TTL_OFFSET] == 0) return;
    p[TTL_OFFSET]--;
    delay(random(20, 200));  // spread retransmissions to limit collisions
    radioSend(p, PACKET_SIZE);
}
