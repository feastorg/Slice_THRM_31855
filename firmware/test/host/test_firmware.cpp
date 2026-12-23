// The firmware on the board's pins: channel order, faults on serial and I2C,
// the channel enables and the e-stop.
#include <Arduino.h>
#include "check.h"
#include "../../src/main.cpp"

// Four converters on one SO line, each on its own CS.
static uint32_t chip[4];
static bool stuckHigh = false;
static uint8_t spi(uint8_t)
{
    static int sent = 0, last = -1;
    int sel = -1, count = 0;
    for (int i = 0; i < 4; i++)
        if (hostLevel[6 + i] == LOW)
        {
            sel = i;
            count++;
        }
    CHECK(count == 1);
    if (stuckHigh)
        return 0xFF;
    if (sel != last || sent == 4)
        sent = 0;
    last = sel;
    return chip[sel] >> (24 - 8 * sent++);
}
static uint32_t celsius(float c) { return (uint32_t)(uint16_t)((int)(c * 4) * 4) << 16 | 0x1900; }

static void run(int ms)
{
    while (ms--)
    {
        hostMs++;
        loop();
    }
}
static std::string sendLine(const char *s)
{
    Serial.out.clear();
    Serial.in += s;
    run(1);
    return Serial.out;
}
static float at(const std::string &s, int i)
{
    float f;
    memcpy(&f, s.data() + 4 * i, 4);
    return f;
}

int main()
{
    hostSpi = spi;
    hostLevel[2] = LOW;
    hostMsStep = 1;
    setup();
    hostMsStep = 0;
    CHECK(hostMode[2] == INPUT);
    for (int p = 6; p <= 9; p++)
        CHECK(hostMode[p] == OUTPUT && hostLevel[p] == HIGH);
    CHECK(hostWdtOn);
    CHECK(Wire.address == 18);
    CHECK(isnan(at(Wire.hostRead(), 0))); // no reading yet is not a temperature

    // Each channel on its own CS, a fault as nan with its bits.
    chip[0] = celsius(25.25f);
    chip[1] = 0x7FFC0000 | 0x1900 | 1UL << 16 | MAX31855_OPEN;
    chip[2] = celsius(-1.0f);
    chip[3] = 0; // not fitted
    run(300);
    CHECK(Serial.out == "25.25, nan, -1.00, nan, 0, 1, 0, 128\r\n");
    CHECK(SPI.last.mode == SPI_MODE0 && SPI.last.clock <= 5000000);
    std::string b = Wire.hostRead();
    CHECK(b.size() == 16);
    CHECK(at(b, 0) == 25.25f && isnan(at(b, 1)) && at(b, 2) == -1.0f && isnan(at(b, 3)));

    // A channel that fails later loses its old value.
    chip[0] |= 1UL << 16 | MAX31855_SHORT_GND;
    run(300);
    CHECK(isnan(at(Wire.hostRead(), 0)));
    chip[0] = celsius(25.25f);
    stuckHigh = true;
    Serial.out.clear();
    run(300);
    CHECK(Serial.out == "nan, nan, nan, nan, 128, 128, 128, 128\r\n");
    stuckHigh = false;
    run(300);

    // The longest line fits the 63 bytes the transmit buffer holds.
    for (int i = 0; i < 4; i++)
        chip[i] = celsius(-250.0f);
    Serial.out.clear();
    run(300);
    CHECK(Serial.out.size() <= 63);
    chip[0] = celsius(25.25f);
    chip[2] = celsius(-1.0f);
    run(300);

    run(10); // past the reading, so a reply is all that is printed
    // Enables, by I2C and by serial.
    Wire.hostWrite(std::string("\0\0\1\0", 4));
    CHECK(Wire.hostRead().size() == 4 && at(Wire.hostRead(), 0) == -1.0f);
    Wire.hostWrite("");                    // a bus scan
    Wire.hostWrite(std::string("\1\1", 2)); // too short
    CHECK(Wire.hostRead().size() == 4);
    CHECK(Wire.available() == 0);
    CHECK(sendLine("1,0,0,1\r\n") == "OK\r\n");
    CHECK(Wire.hostRead().size() == 8 && at(Wire.hostRead(), 0) == 25.25f);
    for (const char *bad : {"1,1,1\n", "1,1,1,1,1\n", "1,1,1,2\n", "\n", "1 1 1 1\n", "1,1,1,1aaaaaaaaaaaa\n"})
        CHECK(sendLine(bad)[0] == 'E');
    CHECK(Wire.hostRead().size() == 8);

    // The e-stop shows on the LED, and readings go on.
    CHECK(bsc_host_led_frame[1] == 50 && bsc_host_led_frame[0] == 0);
    Serial.out.clear();
    run(300);
    CHECK(!Serial.out.empty());
    hostLevel[2] = HIGH;
    run(40);
    CHECK(bsc_host_led_frame[1] == 0 && bsc_host_led_frame[0] == 25);
    CHECK(hostWdtResets > 0);
    return checkReport("test_firmware");
}
