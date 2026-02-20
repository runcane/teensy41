/**
 * @file startup.c
 * @brief Reset Handler and Memory Initialization for i.MX RT1060.
 * * This module performs the low-level hardware initialization required
 * to run a C application, including FlexRAM partitioning, stack pointer 
 * setup, and data/BSS segment initialization.
 */

#include "imxrt.h"
#include <stdint.h>

/* Linker script symbols for memory boundaries */
extern uint32_t _stextload;
extern uint32_t _stext;
extern uint32_t _etext;
extern uint32_t _sdataload;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _flexram_bank_config;
extern uint32_t _estack;

/* Function Prototypes */
void main(void);
static void memory_copy(uint32_t *dest, const uint32_t *src, uint32_t *dest_end);
static void memory_clear(uint32_t *dest, uint32_t *dest_end);

/**
 * @brief Processor Reset Handler.
 * * This is the entry point for the application. It is marked 'naked' because 
 * we manually initialize the Stack Pointer before any C stack frames are created.
 */
__attribute__((section(".startup"), optimize("no-tree-loop-distribute-patterns"), naked))
void ResetHandler(void)
{
    /* 1. Configure FlexRAM Banks 
     * GPR17: Bank configuration (ITCM, DTCM, or OCRAM)
     * GPR16: Enable FlexRAM Management from GPR17
     * GPR14: External Magic for FlexRAM sizing
     */
    IOMUXC_GPR_GPR17 = (uint32_t)&_flexram_bank_config;
    IOMUXC_GPR_GPR16 = 0x00000007;
    IOMUXC_GPR_GPR14 = 0x00AA0000;

    /* 2. Initialize Stack Pointer 
     * We must do this immediately so C functions can be called.
     */
    __asm__ volatile("mov sp, %0" : : "r" (&_estack) : "memory");

    /* 3. Initialize Memory Segments
     * - Copy .text (code) from Flash to RAM (if running from RAM)
     * - Copy .data (initialized variables) from Flash to RAM
     * - Clear .bss (uninitialized variables) to zero
     */
    memory_copy(&_stext, &_stextload, &_etext);
    memory_copy(&_sdata, &_sdataload, &_edata);
    memory_clear(&_sbss, &_ebss);

    /* 4. Enable FPU (Floating Point Unit)
     * Uncomment if using hardware-accelerated floats:
     * SCB_CPACR |= ((3UL << 10*2) | (3UL << 11*2)); 
     */

    /* 5. Branch to Application Entry Point */
    main();

    /* Trap if main ever returns */
    while (1) {
        __asm__ volatile("wfi");
    }
}

/**
 * @brief Copies a block of memory from source to destination.
 */
__attribute__((section(".startup"), optimize("no-tree-loop-distribute-patterns")))
static void memory_copy(uint32_t *dest, const uint32_t *src, uint32_t *dest_end)
{
    if (dest == src) {
        return;
    }
    while (dest < dest_end) {
        *dest++ = *src++;
    }
}

/**
 * @brief Fills a block of memory with zeros.
 */
__attribute__((section(".startup"), optimize("no-tree-loop-distribute-patterns")))
static void memory_clear(uint32_t *dest, uint32_t *dest_end)
{
    while (dest < dest_end) {
        *dest++ = 0;
    }
}
