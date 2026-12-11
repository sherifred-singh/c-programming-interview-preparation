/*
 * ============================================================================
 * Problem: CRC-32 Calculation (IEEE 802.3 Polynomial 0xEDB88320)
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>

static uint32_t crc32_calculate(const uint8_t *data, size_t length)
{
    uint32_t crc = 0xFFFFFFFFU;
    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc >> 1) ^ (0xEDB88320U & -(int32_t)(crc & 1));
        }
    }
    return ~crc;
}

int main(void)
{
    printf("=== Day 27: CRC-32 Data Integrity Engine ===\n\n");
    uint8_t payload[] = "FIRMWARE_V1.0_IMAGE_HEADER";
    uint32_t crc = crc32_calculate(payload, sizeof(payload) - 1);
    printf("Payload String: \"%s\"\n", payload);
    printf("CRC-32 Result : 0x%08X\n", crc);
    return 0;
}
