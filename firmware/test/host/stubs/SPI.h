// Host stand-in for the SPI library: a test gets each 16-bit word and the settings.
#pragma once
#include <Arduino.h>
#define MSBFIRST 1
#define SPI_MODE0 0
struct SPISettings
{
    SPISettings(uint32_t hz, uint8_t order, uint8_t mode) : hz(hz), order(order), mode(mode) {}
    uint32_t hz;
    uint8_t order, mode;
};
inline void (*hostSpi)(uint16_t word) = nullptr;
inline SPISettings hostSpiSettings(0, 0, 0xFF);
inline int hostSpiBegins = 0;
struct SPIClass
{
    void begin() { hostSpiBegins++; }
    void beginTransaction(SPISettings s) { hostSpiSettings = s; }
    uint16_t transfer16(uint16_t word) { hostSpi(word); return 0; }
};
inline SPIClass SPI;
