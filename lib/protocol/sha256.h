#pragma once
#include <stddef.h>
#include <stdint.h>

// HMAC-SHA256. Key up to 64 bytes, message up to 64 bytes.
void hmacSha256(const uint8_t* key, size_t keyLen,
                const uint8_t* msg, size_t msgLen, uint8_t out[32]);
