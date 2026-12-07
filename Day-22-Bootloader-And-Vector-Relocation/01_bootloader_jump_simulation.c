/*
 * ============================================================================
 * Problem: Bootloader Vector Table Validation & Application Jump Sequence
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>

#define SRAM_BASE_ADDR   0x20000000U
#define SRAM_END_ADDR    0x20020000U /* 128 KB SRAM */
#define FLASH_APP_BASE   0x08008000U
#define FLASH_APP_END    0x08080000U

typedef void (*app_entry_t)(void);

typedef struct {
    uint32_t initial_sp;
    uint32_t reset_handler_addr;
    uint32_t app_magic;
    uint32_t app_checksum;
} app_header_t;

static bool g_app_jumped = false;

static void simulated_app_reset_handler(void)
{
    g_app_jumped = true;
    printf(" -> [APP] Application Reset_Handler executing!\n");
}

static uint32_t compute_header_checksum(const app_header_t *hdr)
{
    return hdr->initial_sp ^ hdr->reset_handler_addr ^ hdr->app_magic;
}

static bool bootloader_validate_and_jump(const app_header_t *hdr, app_entry_t host_entry_fn)
{
    if ((NULL == hdr) || (NULL == host_entry_fn)) {
        return false;
    }

    /* 1. Verify Initial MSP falls within valid SRAM bounds and is 8-byte aligned */
    if ((hdr->initial_sp < SRAM_BASE_ADDR) || (hdr->initial_sp > SRAM_END_ADDR) ||
        (0U != (hdr->initial_sp & 0x7U))) {
        return false;
    }

    /* 2. Verify Reset Handler is in App Flash range and has Thumb bit (bit 0 == 1) */
    if ((hdr->reset_handler_addr < FLASH_APP_BASE) || (hdr->reset_handler_addr >= FLASH_APP_END) ||
        (0U == (hdr->reset_handler_addr & 0x1U))) {
        return false;
    }

    /* 3. Verify image integrity checksum */
    if (hdr->app_checksum != compute_header_checksum(hdr)) {
        return false;
    }

    /* 4. On real Cortex-M: __disable_irq(), SCB->VTOR = FLASH_APP_BASE, __set_MSP(), jump */
    host_entry_fn();
    return true;
}

int main(void)
{
    printf("=== Day 22: Bootloader Vector Validation & Jump ===\n\n");

    app_header_t valid_app = {
        .initial_sp = 0x20020000U,
        .reset_handler_addr = 0x08008201U, /* Odd address = Thumb mode */
        .app_magic = 0xDEADBEEFU,
        .app_checksum = 0U
    };
    valid_app.app_checksum = compute_header_checksum(&valid_app);

    /* Test 1: Corrupted checksum must be rejected */
    app_header_t bad_crc = valid_app;
    bad_crc.app_checksum ^= 0x1U;
    assert(!bootloader_validate_and_jump(&bad_crc, simulated_app_reset_handler));
    assert(!g_app_jumped);
    printf("1. Corrupted image rejected safely.\n");

    /* Test 2: Invalid MSP (outside SRAM) must be rejected */
    app_header_t bad_sp = valid_app;
    bad_sp.initial_sp = 0x00000000U;
    bad_sp.app_checksum = compute_header_checksum(&bad_sp);
    assert(!bootloader_validate_and_jump(&bad_sp, simulated_app_reset_handler));
    printf("2. Invalid MSP (0x00000000) rejected safely.\n");

    /* Test 3: Valid image passes checks and executes app entry */
    assert(bootloader_validate_and_jump(&valid_app, simulated_app_reset_handler));
    assert(g_app_jumped);
    printf("3. Valid image verified and jumped cleanly.\n");

    return 0;
}
