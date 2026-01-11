#ifndef __FLASH_SECTORS_H
#define __FLASH_SECTORS_H

#include "main.h"

// Structure for storing information about flash memory sectors
typedef struct {
    uint32_t start_addr;    // Sector start address
    uint32_t end_addr;      // Sector end address
    uint32_t size_kb;       // Sector size in Kb
} FlashSectorInfo;

// ==================== STM32F4xx серия ====================
#if defined(STM32F405xx) || defined(STM32F407xx) || \
    defined(STM32F415xx) || defined(STM32F417xx)

FlashSectorInfo sector_info[] = {
    // Sector 0   16 KBytes
    {0x08000000, 0x08003FFF, 16},
    // Sector 1   16 KBytes
    {0x08004000, 0x08007FFF, 16},
    // Sector 2   16 KBytes
    {0x08008000, 0x0800BFFF, 16},
    // Sector 3   16 KBytes
    {0x0800C000, 0x0800FFFF, 16},
    // Sector 4   64 KBytes
    {0x08010000, 0x0801FFFF, 64},
    // Sector 5   128 KBytes
    {0x08020000, 0x0803FFFF, 128},
    // Sector 6   128 KBytes
    {0x08040000, 0x0805FFFF, 128},
    // Sector 7   128 KBytes
    {0x08060000, 0x0807FFFF, 128},
    // Для 1MB устройств продолжаем
    // Sector 8   128 KBytes
    {0x08080000, 0x0809FFFF, 128},
    // Sector 9   128 KBytes
    {0x080A0000, 0x080BFFFF, 128},
    // Sector 10  128 KBytes
    {0x080C0000, 0x080DFFFF, 128},
    // Sector 11  128 KBytes
    {0x080E0000, 0x080FFFFF, 128}

};

#endif

// ==================== STM32F1xx серия ====================
#if defined(STM32F103xB) || defined(STM32F103xE) || defined(STM32F103xG)

// For STM32F103 64-128KB (medium density) - 1KB pages
// For STM32F103 256-512KB (high density) - 2KB pages
// Example for medium density (128KB)
FlashSectorInfo sector_info[] = {
    // 128KB устройство, 128 страниц по 1KB
    {0x08000000, 0x080003FF, 1},   // Page 0
    {0x08000400, 0x080007FF, 1},   // Page 1
    {0x08000800, 0x08000BFF, 1},   // Page 2
    {0x08000C00, 0x08000FFF, 1},   // Page 3
    {0x08001000, 0x080013FF, 1},   // Page 4
    {0x08001400, 0x080017FF, 1},   // Page 5
    {0x08001800, 0x08001BFF, 1},   // Page 6
    {0x08001C00, 0x08001FFF, 1},   // Page 7
    {0x08002000, 0x080023FF, 1},   // Page 8
    {0x08002400, 0x080027FF, 1},   // Page 9
    {0x08002800, 0x08002BFF, 1},   // Page 10
    {0x08002C00, 0x08002FFF, 1},   // Page 11
    {0x08003000, 0x080033FF, 1},   // Page 12
    {0x08003400, 0x080037FF, 1},   // Page 13
    {0x08003800, 0x08003BFF, 1},   // Page 14
    {0x08003C00, 0x08003FFF, 1},   // Page 15
    {0x08004000, 0x080043FF, 1},   // Page 16
    {0x08004400, 0x080047FF, 1},   // Page 17
    {0x08004800, 0x08004BFF, 1},   // Page 18
    {0x08004C00, 0x08004FFF, 1},   // Page 19
    {0x08005000, 0x080053FF, 1},   // Page 20
    {0x08005400, 0x080057FF, 1},   // Page 21
    {0x08005800, 0x08005BFF, 1},   // Page 22
    {0x08005C00, 0x08005FFF, 1},   // Page 23
    {0x08006000, 0x080063FF, 1},   // Page 24
    {0x08006400, 0x080067FF, 1},   // Page 25
    {0x08006800, 0x08006BFF, 1},   // Page 26
    {0x08006C00, 0x08006FFF, 1},   // Page 27
    {0x08007000, 0x080073FF, 1},   // Page 28
    {0x08007400, 0x080077FF, 1},   // Page 29
    {0x08007800, 0x08007BFF, 1},   // Page 30
    {0x08007C00, 0x08007FFF, 1},   // Page 31
    // Для 128KB устройств продолжаем до 128KB
    {0x08008000, 0x080083FF, 1},   // Page 32
    {0x08008400, 0x080087FF, 1},   // Page 33
    {0x08008800, 0x08008BFF, 1},   // Page 34
    {0x08008C00, 0x08008FFF, 1},   // Page 35
    // ... и так далее до 128KB
};

#endif

// ==================== STM32H7xx серия ====================
#if defined(STM32H743xx) || defined(STM32H753xx) || \
    defined(STM32H750xx) || defined(STM32H742xx) || \
    defined(STM32H745xx) || defined(STM32H755xx) || \
    defined(STM32H747xx) || defined(STM32H757xx)

// Для H7 серии - банк 1
FlashSectorInfo sector_info[] = {
    // Sector 0   128 KBytes
    {0x08000000, 0x0801FFFF, 128},
    // Sector 1   128 KBytes
    {0x08020000, 0x0803FFFF, 128},
    // Sector 2   128 KBytes
    {0x08040000, 0x0805FFFF, 128},
    // Sector 3   128 KBytes
    {0x08060000, 0x0807FFFF, 128},
    // Sector 4   128 KBytes
    {0x08080000, 0x0809FFFF, 128},
    // Sector 5   128 KBytes
    {0x080A0000, 0x080BFFFF, 128},
    // Sector 6   128 KBytes
    {0x080C0000, 0x080DFFFF, 128},
    // Sector 7   128 KBytes
    {0x080E0000, 0x080FFFFF, 128}
};

#endif


#endif // __FLASH_SECTORS_H
