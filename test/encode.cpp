#include <cstdio>
#include "packet.h"

int main() {
    uint8_t key[16], out[PACKET_SIZE];
    for (int i = 0; i < 16; ++i) key[i] = i;
    Reading r{PACKET_ALERT, 1, 42, 5, 6150, 1500, 2500, 1, 255};
    encodePacket(r, key, sizeof(key), out);
    for (uint8_t b : out) printf("%02x", b);
    printf("\n");
}
