// Slice_VCAC bench test sketch, for steps 7 to 11 of docs/testing.md, without mains. It is
// not the product firmware: no calibration, no volts or amperes of the line, nothing on
// I2C.
//
// NOT A MAINS DETECTOR: a broken transformer, amplifier or pot also gives an RMS value of
// 0. It never shows that the board may be touched.
//
// Serial, 115200 baud, single characters:
//   v, c     the voltage pot (U3) or the current pot (U5) gets the next codes
//   6, 1, 2  its code 64, 128 or 256
// One line per second:
//   D2=0 A0 mean 2500 rms 55 mV, A2 mean 2500 rms 2 mV, pot v 128 (not a mains detector)
#include <Arduino.h>
#include <SPI.h>
#include <avr/wdt.h>
#include <bread_slice_core.h>
#include <bsc_status_led.h>

static const uint8_t ESTOP_PIN = 2;
static const uint8_t INT_PIN = 3;
static const uint8_t SYNC_PIN = 4;
static const uint8_t VOLTAGE_CS = 7; // U3, MCP4161
static const uint8_t CURRENT_CS = 8; // U5, MCP4161

static const unsigned long PRINT_MS = 1000;
static const unsigned long SAMPLE_MS = 200; // 10 periods at 50 Hz, 12 at 60 Hz
static const float MV_PER_COUNT = 5000.0 / 1024; // for a +5V of 5.0 V
static const int LINE_MAX = 105;

// No internal pull-up, as on every Slice. The board drives no outputs, so a stop only
// shows; readings go on, and so do the characters.
static bsc::EStop estop(ESTOP_PIN, bsc::EStop::NoPullUp);
static bsc::StatusLed statusLed;

static char pot = 'v';
static int sentCode[2] = {-1, -1}; // of v and c since the start; the pots cannot be read

struct Channel
{
    long sum, squares; // of counts from the middle: 4000 readings fit
    bool clips;
    void add(int counts)
    {
        const long x = counts - 512;
        sum += x;
        squares += x * x;
        clips |= counts < 10 || counts > 1013;
    }
};

static void writePot(int code)
{
    // Volatile wiper 0, write: the command bits are all 0 (MCP4161 data sheet, table 7-2).
    const uint8_t cs = pot == 'v' ? VOLTAGE_CS : CURRENT_CS;
    digitalWrite(cs, LOW);
    SPI.transfer16(code);
    digitalWrite(cs, HIGH);
    sentCode[pot == 'c'] = code;
}

static void command(char c)
{
    switch (c)
    {
    case 'v':
    case 'c':
        pot = c;
        break;
    case '6':
        writePot(64);
        break;
    case '1':
        writePot(128);
        break;
    case '2':
        writePot(256);
        break;
    }
}

static void printChannel(const Channel &ch, unsigned n)
{
    const float mean = (float)ch.sum / n;
    const float square = (float)ch.squares / n - mean * mean;
    Serial.print(F(" mean "));
    Serial.print(lround((mean + 512) * MV_PER_COUNT));
    Serial.print(F(" rms "));
    Serial.print(lround(sqrt(square > 0 ? square : 0) * MV_PER_COUNT));
    Serial.print(F(" mV"));
    // At 0 V or +5V: the RMS value is too low then, and 0 if the amplifier is dead.
    if (ch.clips)
        Serial.print(F(" CLIPS"));
}

static void outputHigh(uint8_t pin)
{
    digitalWrite(pin, HIGH);
    pinMode(pin, OUTPUT);
}

void setup()
{
    // The flag of a watchdog reset keeps the watchdog on, at 16 ms, whatever
    // wdt_disable() does. Without a bootloader nothing else clears it.
    MCUSR = 0;
    wdt_disable();
    outputHigh(VOLTAGE_CS);
    outputHigh(CURRENT_CS);
    // Both go straight to the slot bus, which other Slices share.
    pinMode(INT_PIN, INPUT);
    pinMode(SYNC_PIN, INPUT);
    estop.begin();
    statusLed.begin();
    statusLed.set(bsc::StatusLed::Boot);
    SPI.begin();
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0)); // for good
    Serial.begin(115200);
    bsc::bootWait(estop, 1000, nullptr);
    wdt_enable(WDTO_1S);
}

void loop()
{
    wdt_reset();
    const unsigned long now = millis();
    estop.poll(now);
    statusLed.set(bsc::StatusLed::stateFor(estop.asserted(), false));

    if (Serial.available())
        command(Serial.read());

    // One pair of readings a pass, for the first 0.2 s of each second.
    static unsigned long start = 0;
    static unsigned n = 0;
    static Channel a0, a2;
    static bool printed = true;
    if (now - start >= PRINT_MS)
    {
        start = now;
        n = 0;
        a0 = a2 = Channel();
        printed = false;
    }
    if (printed)
        return;
    if (now - start < SAMPLE_MS)
    {
        a0.add(analogRead(A0));
        a2.add(analogRead(A2));
        n++;
        return;
    }
    printed = true;
    if (Serial.availableForWrite() < LINE_MAX)
        return;
    Serial.print(F("D2="));
    Serial.print(digitalRead(ESTOP_PIN));
    Serial.print(F(" A0"));
    printChannel(a0, n);
    Serial.print(F(", A2"));
    printChannel(a2, n);
    Serial.print(F(", pot "));
    Serial.print(pot);
    Serial.print(' ');
    if (sentCode[pot == 'c'] < 0)
        Serial.print('?');
    else
        Serial.print(sentCode[pot == 'c']);
    Serial.println(F(" (not a mains detector)"));
}
