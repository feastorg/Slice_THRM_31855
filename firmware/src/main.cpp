// Slice_THRM_31855: four K thermocouples through MAX31855K converters.
//
// Serial, 115200 baud, every 300 ms: the four temperatures in °C, then the
// four fault codes (max31855.h). A channel with a fault reads nan.
//   25.25, nan, 20.00, 19.75, 0, 1, 0, 0
//
// I2C: a read returns one little-endian float per enabled channel, NaN for a
// channel with a fault. A write of four bytes, each 0 or 1 and not all 0,
// disables (0) or enables (1) channels 1 to 4; so does "1,1,0,1" on serial,
// which also takes all 0. All start enabled.
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <avr/wdt.h>
#include <bread_slice_core.h>
#include <bsc_status_led.h>

#include "max31855.h"

#ifndef I2C_ADR
#define I2C_ADR 18
#endif

static const uint8_t CHANNELS = 4;
static const uint8_t CS_PIN[CHANNELS] = {6, 7, 8, 9}; // T1 to T4
static const uint8_t ESTOP_PIN = 2;
// A conversion takes up to 100 ms and runs only while CS is high.
static const unsigned long READ_MS = 300;

// Bus e-stop, LOW = stop. No internal pull-up: it would hold an open line at
// run. The board drives no outputs, so a stop only shows; readings go on.
static bsc::EStop estop(ESTOP_PIN, bsc::EStop::NoPullUp);
static bsc::StatusLed statusLed;

static Max31855Reading reading[CHANNELS]; // written with interrupts off
static volatile uint8_t enabled[CHANNELS] = {1, 1, 1, 1};

static Max31855Reading readChannel(uint8_t ch)
{
    // Mode 0: the first bit is out when CS falls, the next after each falling
    // edge. The chip allows 5 MHz.
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(CS_PIN[ch], LOW);
    uint32_t raw = 0;
    for (uint8_t i = 0; i < 4; i++)
        raw = raw << 8 | SPI.transfer(0);
    digitalWrite(CS_PIN[ch], HIGH);
    SPI.endTransaction();
    return max31855Decode(raw);
}

static void readAll()
{
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
    {
        const Max31855Reading r = readChannel(ch);
        noInterrupts();
        reading[ch] = r;
        interrupts();
    }
}

// At most 58 characters, so it fits the empty transmit buffer.
static void printReadings()
{
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
    {
        Serial.print(reading[ch].celsius);
        Serial.print(F(", "));
    }
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
    {
        Serial.print(reading[ch].fault);
        if (ch < CHANNELS - 1)
            Serial.print(F(", "));
    }
    Serial.println();
}

static void onRequest()
{
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
        if (enabled[ch])
            Wire.write((const uint8_t *)&reading[ch].celsius, sizeof(float));
}

static void onReceive(int count)
{
    // Any other write changes nothing. That covers an address probe's empty
    // write and every CRUMBS frame without a payload: a scan's is 00 00 00 00,
    // and in the others the type, the opcode or the CRC is above 1.
    uint8_t b[CHANNELS];
    uint8_t all = 0;
    if (count == CHANNELS)
        for (uint8_t ch = 0; ch < CHANNELS; ch++)
            all |= b[ch] = Wire.read();
    if (all == 1)
        for (uint8_t ch = 0; ch < CHANNELS; ch++)
            enabled[ch] = b[ch];
    while (Wire.available())
        Wire.read();
}

// "1,1,0,1", and nothing else.
static bool parseEnables(const char *s)
{
    for (uint8_t i = 0; i < 2 * CHANNELS - 1; i++)
        if (i % 2 ? s[i] != ',' : (s[i] != '0' && s[i] != '1'))
            return false;
    if (s[2 * CHANNELS - 1] != '\0')
        return false;
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
        enabled[ch] = s[2 * ch] == '1';
    return true;
}

// At most one line per loop pass.
static void pollSerial()
{
    static char line[12];
    static uint8_t n = 0; // stops at sizeof line, which marks a line too long
    while (Serial.available())
    {
        const char c = Serial.read();
        if (c == '\r')
            continue;
        if (c != '\n')
        {
            if (n < sizeof line)
                line[n++] = c;
            continue;
        }
        const bool fits = n < sizeof line;
        if (fits)
            line[n] = '\0';
        n = 0;
        Serial.println(fits && parseEnables(line) ? F("OK") : F("ERR: want 1,1,0,1"));
        return;
    }
}

void setup()
{
    // The flag of a watchdog reset keeps the watchdog on, at 16 ms, whatever
    // wdt_disable() does. Without a bootloader nothing else clears it.
    MCUSR = 0;
    wdt_disable();
    for (uint8_t ch = 0; ch < CHANNELS; ch++)
    {
        digitalWrite(CS_PIN[ch], HIGH);
        pinMode(CS_PIN[ch], OUTPUT);
        reading[ch] = {NAN, MAX31855_NO_CONVERTER}; // until the first read
    }
    SPI.begin();
    estop.begin();
    statusLed.begin();
    statusLed.set(bsc::StatusLed::Boot);
    Serial.begin(115200);
    Wire.onReceive(onReceive);
    Wire.onRequest(onRequest);
    Wire.begin(I2C_ADR);
    // Also covers the converters' 200 ms power-up time.
    bsc::bootWait(estop, 1000, nullptr);
    wdt_enable(WDTO_1S);
}

void loop()
{
    wdt_reset();
    estop.poll(millis());
    statusLed.set(bsc::StatusLed::stateFor(estop.asserted(), false));

    static unsigned long lastRead = 0;
    if (millis() - lastRead >= READ_MS)
    {
        lastRead = millis();
        readAll();
        printReadings();
    }
    pollSerial();
}
