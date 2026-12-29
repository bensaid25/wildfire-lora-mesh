#pragma once
#include <stddef.h>
#include <stdint.h>

constexpr uint8_t PROTOCOL_VERSION = 1;
constexpr size_t PACKET_SIZE = 25;
constexpr size_t TTL_OFFSET = 8;

enum PacketType : uint8_t { PACKET_DATA = 1, PACKET_ALERT = 2 };

struct Reading {
    uint8_t type;
    uint16_t source;
    uint32_t sequence;
    uint8_t ttl;
    int16_t temperature;  // degrees C x 100
    uint16_t humidity;    // % x 100
    uint16_t smoke;       // raw ADC
    uint8_t flame;
    uint8_t battery;      // %, 255 = not measured
};

void encodePacket(const Reading& r, const uint8_t* key, size_t keyLen, uint8_t out[PACKET_SIZE]);
uint16_t packetSource(const uint8_t* p);
uint32_t packetSequence(const uint8_t* p);
