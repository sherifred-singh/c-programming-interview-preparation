/*
 * ============================================================================
 * Problem: Industrial Telemetry Frame Encoder & Decoder
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define FRAME_START 0xAAU
#define FRAME_END   0x55U

typedef struct {
    uint8_t  start;
    uint8_t  cmd;
    uint16_t data;
    uint8_t  checksum;
    uint8_t  end;
} packet_t;

static uint8_t calc_xor_chk(uint8_t cmd, uint16_t data) {
    return (uint8_t)(cmd ^ (data & 0xFF) ^ (data >> 8));
}

int main(void)
{
    printf("=== Day 29: Live Interview Coding: Telemetry Frame Engine ===\n\n");

    /* 1. Build and encode */
    packet_t tx = {
        .start = FRAME_START,
        .cmd = 0x05, /* Set Relay */
        .data = 120, /* 120s timer */
        .checksum = calc_xor_chk(0x05, 120),
        .end = FRAME_END
    };

    printf("Encoded Frame: [0x%02X] CMD:0x%02X DATA:%u CHK:0x%02X [0x%02X]\n",
           tx.start, tx.cmd, tx.data, tx.checksum, tx.end);

    /* 2. Decode and verify */
    if (tx.start == FRAME_START && tx.end == FRAME_END) {
        uint8_t expected_chk = calc_xor_chk(tx.cmd, tx.data);
        if (expected_chk == tx.checksum) {
            printf("SUCCESS: Frame Received & Checksum Verified Cleanly!\n");
        } else {
            printf("ERROR: Checksum Mismatch!\n");
        }
    }

    return 0;
}
