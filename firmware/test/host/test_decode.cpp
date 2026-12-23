// max31855Decode against the data sheet's Table 4 and the faults of Table 3.
#include "check.h"
#include "max31855.h"

static const uint32_t CJ25 = 0x1900; // 25 °C at the reference junction
static uint32_t frame(uint16_t bits14, uint32_t rest = CJ25) { return (uint32_t)bits14 << 18 | rest; }

int main()
{
    const struct { uint16_t bits; float c; } table4[] = {
        {0b01100100000000, 1600.00f}, {0b00111110100000, 1000.00f}, {0b00000110010011, 100.75f},
        {0b00000001100100, 25.00f},   {0b00000000000000, 0.00f},    {0b11111111111111, -0.25f},
        {0b11111111111100, -1.00f},   {0b11110000011000, -250.00f},
    };
    for (const auto &t : table4)
    {
        const Max31855Reading r = max31855Decode(frame(t.bits));
        CHECK(r.fault == 0);
        CHECK(r.celsius == t.c);
    }

    // An open input also reads 01 1111 1111 1111: never a temperature.
    const uint32_t D16 = 1UL << 16;
    for (uint8_t f = 1; f <= 7; f++)
    {
        const Max31855Reading r = max31855Decode(frame(0x1FFF, D16 | CJ25 | f));
        CHECK(r.fault == f);
        CHECK(isnan(r.celsius));
    }

    const uint32_t invalid[] = {
        0x00000000, 0xFFFFFFFF,       // no converter, or SO stuck
        frame(100, CJ25 | 1UL << 17), // D17 and D3 always read 0
        frame(100, CJ25 | 1UL << 3),
        frame(100, CJ25 | D16),       // D16 without a fault bit
        frame(100, CJ25 | 1),         // a fault bit without D16
    };
    for (uint32_t raw : invalid)
    {
        CHECK(max31855Decode(raw).fault == MAX31855_NO_CONVERTER);
        CHECK(isnan(max31855Decode(raw).celsius));
    }
    return checkReport("test_decode");
}
