/**
 * @file bootdata.c
 * @brief Boot Configuration and Flash Configuration Block for i.MX RT1060.
 * * Defines the Image Vector Table (IVT), Boot Data, and FlexSPI NOR configuration
 * required by the ROM bootloader to initialize external Flash and jump to the application.
 */

#include <stdint.h>

/* External symbols defined in the linker script */
extern void ResetHandler(void);
extern unsigned long _estack;
extern unsigned long _flashimagelen;

/**
 * @section Boot Data
 * Provides the bootloader with the address and length of the image.
 */
__attribute__ ((section(".bootdata"), used))
const uint32_t BootData[3] = {
    0x60000000,                /* Start address of the flash image (FlexSPI) */
    (uint32_t)&_flashimagelen, /* Total length of the image */
    0                          /* Reserved */
};

/**
 * @section HAB CSF
 * Placeholder for High Assurance Boot (HAB) Command Sequence File signature.
 */
__attribute__ ((section(".csf"), used))
const uint32_t hab_csf[768];

/**
 * @section Image Vector Table (IVT)
 * Fixed-format table used by the ROM bootloader to find the entry point and config data.
 */
__attribute__ ((section(".ivt"), used))
const uint32_t ImageVectorTable[8] = {
    0x432000D1,                 /* Header: Tag=0xD1, Len=0x0020, Ver=0x43 */
    (uint32_t)&ResetHandler,    /* Entry point: Reset Handler address */
    0,                          /* Reserved */
    0,                          /* DCD pointer (not used) */
    (uint32_t)BootData,         /* Absolute address of Boot Data */
    (uint32_t)ImageVectorTable, /* Self-referential pointer to IVT */
    (uint32_t)hab_csf,          /* Pointer to CSF (security) */
    0                           /* Reserved */
};

/**
 * @section FlexSPI NOR Configuration
 * Configures the FlexSPI peripheral for the specific Flash chip (e.g., Teensy 4.1 8MB).
 * References: NXP RT1060 RM, Section 8.6.3.1
 */
__attribute__ ((section(".flashconfig"), used))
uint32_t FlexSPI_NOR_Config[128] = {
    /* --- Common FlexSPI Configuration Block (448 bytes) --- */
    0x42464346,     /* 0x00: Tag 'FCFB' */
    0x56010000,     /* 0x04: Version V1.1.0 */
    0,              /* 0x08: Reserved */
    0x00030301,     /* 0x0C: columnAddrWidth, dataSetupTime, dataHoldTime, readSampleClkSrc */

    0x00000000,     /* 0x10: waitTimeCfgCommands, deviceModeCfgEnable */
    0,              /* 0x14: deviceModeSeq */
    0,              /* 0x18: deviceModeArg */
    0x00000000,     /* 0x1C: configCmdEnable */

    0, 0, 0, 0,     /* 0x20-0x2C: configCmdSeqs */
    0, 0, 0, 0,     /* 0x30-0x3C: cfgCmdArgs */

    0x00000000,     /* 0x40: controllerMiscOption */
    0x00080401,     /* 0x44: lutCustomSeqEnable, serialClkFreq, sflashPadType, deviceType */
    0, 0,           /* 0x48-0x4C: Reserved */

    0x00800000,     /* 0x50: sflashA1Size = 8MB (Teensy 4.1) */
    0, 0, 0,        /* 0x54-0x5C: sflashA2Size, sflashB1Size, sflashB2Size */

    0, 0, 0, 0,     /* 0x60-0x6C: Pad setting overrides */
    0, 0, 0,        /* 0x70-0x78: Timeouts and intervals */
    0x00000000,     /* 0x7C: busyBitPolarity, busyOffset */

    /* --- Lookup Table (LUT) for Flash Commands --- */
    0x0A1804EB,     /* 0x80: LUT[0] - Fast Read Quad I/O */
    0x26043206,     /* 0x84: LUT[1] */
    0, 0,           /* 0x88-0x8C: LUT[2-3] */

    0x24040405,     /* 0x90: LUT[4] - Read Status */
    0, 0, 0,        /* 0x94-0x9C: LUT[5-7] */

    0, 0, 0, 0,     /* 0xA0-0xAC: LUT[8-11] */

    0x00000406,     /* 0xB0: LUT[12] - Write Enable */
    0, 0, 0,        /* 0xB4-0xBC: LUT[13-15] */

    0, 0, 0, 0,     /* 0xC0-0xCC: LUT[16-19] */

    0x08180420,     /* 0xD0: LUT[20] - Erase Sector */
    0, 0, 0,        /* 0xD4-0xDC: LUT[21-23] */

    0, 0, 0, 0,     /* 0xE0-0xEC: LUT[24-27] */
    0, 0, 0, 0,     /* 0xF0-0xFC: LUT[28-31] */

    0x081804D8,     /* 0x100: LUT[32] - Erase Block */
    0, 0, 0,        /* 0x104-0x10C: LUT[33-35] */

    0x08180402,     /* 0x110: LUT[36] - Page Program */
    0x00002004,     /* 0x114: LUT[37] */
    0, 0,           /* 0x118-0x11C: LUT[38-39] */

    0, 0, 0, 0,     /* 0x120-0x12C: LUT[40-43] */

    0x00000460,     /* 0x130: LUT[44] - Chip Erase */
    0, 0, 0,        /* 0x134-0x13C: LUT[45-47] */

    0, 0, 0, 0,     /* 0x140-0x14C: LUT[48-51] */
    0, 0, 0, 0,     /* 0x150-0x15C: LUT[52-55] */
    0, 0, 0, 0,     /* 0x160-0x16C: LUT[56-59] */
    0, 0, 0, 0,     /* 0x170-0x17C: LUT[60-63] */

    /* Index pointers to LUT sequences */
    0, 0, 0, 0,     /* 0x180: Read, ReadStatus, WriteEnable, EraseSector */
    0, 0, 0, 0,     /* 0x190: PageProgram, ChipErase, Dummy, Unused */
    0, 0, 0, 0,     /* 0x1A0: Unused */
    0, 0, 0, 0,     /* 0x1B0: Reserved */

    /* --- Serial NOR Configuration Block (64 bytes) --- */
    256,            /* 0x1C0: pageSize */
    4096,           /* 0x1C4: sectorSize */
    1,              /* 0x1C8: ipCmdSerialClkFreq */
    0,              /* 0x1CC: Reserved */

    0x00010000,     /* 0x1D0: blockSize (64KB) */
    0, 0, 0,        /* 0x1D4-0x1DC: Reserved */
    0, 0, 0, 0,     /* 0x1E0-0x1EC: Reserved */
    0, 0, 0, 0      /* 0x1F0-0x1FC: Reserved */
};