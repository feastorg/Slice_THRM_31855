// The MAX31855's 32-bit frame (data sheet 19-5793 Rev 5, Tables 2 to 4).
#pragma once
#include <math.h>
#include <stdint.h>

enum : uint8_t
{
    MAX31855_OPEN = 0x01,          // D0: thermocouple open
    MAX31855_SHORT_GND = 0x02,     // D1: shorted to GND
    MAX31855_SHORT_VCC = 0x04,     // D2: shorted to VCC
    MAX31855_NO_CONVERTER = 0x80,  // not from the chip: not a valid frame
};

struct Max31855Reading
{
    float celsius; // NAN with any fault
    uint8_t fault; // 0, or the flags above
};

inline Max31855Reading max31855Decode(uint32_t raw)
{
    uint8_t fault = raw & 0x07;
    const bool faultBit = raw & (1UL << 16);
    // A missing converter or a broken line reads as all 0, since R6 pulls SO
    // down, or as all 1. D17 and D3 always read 0, and D16 is set exactly when
    // a fault bit is. All 0 would also be 0 °C at both junctions, to the LSB:
    // that reads as a fault for as long as it lasts.
    if (raw == 0 || (raw & 0x00020008UL) || faultBit != (fault != 0))
        fault = MAX31855_NO_CONVERTER;
    if (fault)
        return {NAN, fault};
    // D31..D18: signed, 0.25 °C per LSB.
    return {(int16_t)(raw >> 16) / 4 * 0.25f, 0};
}
