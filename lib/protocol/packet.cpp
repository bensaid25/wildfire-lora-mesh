#include "packet.h"
#include <string.h>
#include "sha256.h"

static void put16(uint8_t* p, uint16_t v) { p[0] = v >> 8; p[1] = v & 0xFF; }

void encodePacket(const Reading& r, const uint8_t* key, size_t keyLen, uint8_t out[PACKET_SIZE]) {
    out[0] = PROTOCOL_VERSION;
    out[1] = r.type;
    put16(out + 2, r.source);
    put16(out + 4, r.sequence >> 16);
    put16(out + 6, r.sequence & 0xFFFF);
    out[TTL_OFFSET] = r.ttl;
    put16(out + 9, static_cast<uint16_t>(r.temperature));
    put16(out + 11, r.humidity);
    put16(out + 13, r.smoke);
    out[15] = r.flame;
    out[16] = r.battery;

    // The MAC covers everything except TTL, which relays modify.
    uint8_t signedData[16], mac[32];
    memcpy(signedData, out, 8);
    memcpy(signedData + 8, out + 9, 8);
    hmacSha256(key, keyLen, signedData, sizeof(signedData), mac);
    memcpy(out + 17, mac, 8);
}

uint16_t packetSource(const uint8_t* p) { return (p[2] << 8) | p[3]; }

uint32_t packetSequence(const uint8_t* p) {
    return (uint32_t(p[4]) << 24) | (uint32_t(p[5]) << 16) | (uint32_t(p[6]) << 8) | p[7];
}
