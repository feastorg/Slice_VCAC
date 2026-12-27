// The firmware on a model of the two channels and the two pots (MCP4161).
#include <Arduino.h>
#include "check.h"
#include "../../src/main.cpp"

enum { STOP = 2, CS_V = 7, CS_C = 8 };

// ---- The channels: a mean and an RMS value in mV, at `hz`. One reading takes 0.112 ms.
static double mean0 = 2500, rms0, mean2 = 2500, rms2, hz = 60;
static double us; // of the readings
static int reads0, reads2;
static int analogStub(uint8_t pin)
{
    if (pin != A0 && pin != A2)
        return 0;
    (pin == A0 ? reads0 : reads2)++;
    us += 112;
    hostMs = us / 1000;
    const double mv = (pin == A0 ? mean0 : mean2) +
                      (pin == A0 ? rms0 : rms2) * sqrt(2) * sin(2 * M_PI * hz * us / 1e6);
    const int counts = floor(mv * 1024 / 5000);
    return counts < 0 ? 0 : counts > 1023 ? 1023 : counts;
}

// ---- The pots: 16 clocks with one chip select LOW.
static int code[2], writes;
static bool badWrite;
static void spi(uint16_t word)
{
    const bool v = hostLevel[CS_V] == LOW, c = hostLevel[CS_C] == LOW;
    badWrite |= v == c || word >> 9; // address 0, write, up to 511
    code[c] = word;
    writes++;
}
static bool startHigh = true; // a chip select is HIGH before it is an output
static void onMode(uint8_t pin, int mode)
{
    if (mode == OUTPUT)
        startHigh &= hostLevel[pin] == HIGH;
}

static bool led(int r, int g, int b)
{
    const uint8_t *f = bsc_host_led_frame; // green, red, blue
    return f[0] == g && f[1] == r && f[2] == b;
}
static std::string run(int ms)
{
    Serial.out.clear();
    for (const double end = us + ms * 1000.0; us < end;)
    {
        us += 50; // the rest of a pass
        hostMs = us / 1000;
        loop();
    }
    return Serial.out;
}
static std::string send(const char *s)
{
    Serial.in += s;
    return run(1000);
}
// The only line, with its two mean and RMS values.
static int m0, r0, m2, r2;
static bool values(const std::string &s)
{
    int end = 0;
    char d;
    return sscanf(s.c_str(), "D2=%c A0 mean %d rms %d mV, A2 mean %d rms %d mV, pot %*c %*s (not a mains detector)%n",
                  &d, &m0, &r0, &m2, &r2, &end) == 5 && end && (size_t)end + 2 == s.size();
}
static bool near(double is, double want, double by)
{
    if (fabs(is - want) <= by)
        return true;
    printf("%g, not %g\n", is, want);
    return false;
}

int main()
{
    hostSpi = spi;
    hostAnalog = analogStub;
    hostOnMode = onMode;

    // Power-up with J1 pin 6 open: a stop.
    static bool blue = true; // all through the boot wait
    hostOnRead = [] { blue = blue && led(0, 0, 50); };
    hostMsStep = 1;
    setup();
    hostMsStep = 0;
    hostOnRead = nullptr;
    us = hostMs * 1000.0;
    CHECK(blue && led(0, 0, 50));
    CHECK(startHigh);
    CHECK(Serial.baud == 115200);
    CHECK(estop.asserted()); // the boot wait sampled the line
    CHECK(hostWdtWentOff && hostWdtOffFirst);
    CHECK(hostWdtOn && hostWdtTimeout == WDTO_1S && hostWdtOnMs >= 1000);
    // The LED's D5, and D11 and D13 are set in their own libraries.
    for (int p = 0; p < 22; p++)
        CHECK(hostMode[p] == (p >= 2 && p <= 4 ? INPUT : p == CS_V || p == CS_C ? OUTPUT : -1));
    CHECK(hostLevel[CS_V] == HIGH && hostLevel[CS_C] == HIGH);
    CHECK(hostSpiBegins == 1 && hostSpiSettings.hz == 1000000 && hostSpiSettings.mode == SPI_MODE0 &&
          hostSpiSettings.order == MSBFIRST);

    // One line a second, also in a stop. Nothing is written to a pot by itself.
    CHECK(run(1000) == "D2=0 A0 mean 2500 rms 0 mV, A2 mean 2500 rms 0 mV, pot v ? (not a mains detector)\r\n");
    hostWdtResets = 0;
    CHECK(values(run(1000)));
    CHECK(hostWdtResets > 1000);
    CHECK(writes == 0);
    CHECK(led(50, 0, 0));

    run(500); // so that a change here never falls into the 0.2 s of readings
    // RMS values over the page's range, at 50 and 60 Hz, on one channel at a time. Counts
    // are cut off, not rounded, so a mean is half a count, 2.4 mV, low.
    for (hz = 50; hz < 61; hz += 10)
        for (double rms : {10.0, 55.0, 350.0, 850.0, 1600.0})
        {
            rms0 = rms;
            CHECK(values(run(1000)) && near(m0, 2500, 6) && near(r0, rms, 2 + rms * 0.005) && m2 == 2500 && r2 == 0);
            rms0 = 0;
            rms2 = rms;
            CHECK(values(run(1000)) && near(m2, 2500, 6) && near(r2, rms, 2 + rms * 0.005) && m0 == 2500 && r0 == 0);
            rms2 = 0;
        }
    // 0.2 s of both, and none in the rest of the second.
    reads0 = reads2 = 0;
    run(1000);
    CHECK(reads0 == reads2 && near(reads0, 200 / 0.274, 10));

    // A dead amplifier and a clipped sine say so. The longest line fits.
    mean0 = 0;
    CHECK(run(1000).find("A0 mean 0 rms 0 mV CLIPS, A2 mean 2500 rms 0 mV, ") != std::string::npos);
    mean0 = 5000;
    CHECK(run(1000).find("A0 mean 4995 rms 1 mV CLIPS, A2 mean 2500 rms 0 mV, ") != std::string::npos); // 1: float
    mean0 = 2500;
    rms2 = 1900;
    CHECK(run(1000).find(" mV CLIPS, pot") != std::string::npos);
    rms0 = 1e6;
    rms2 = 1e6;
    const std::string longest = send("2");
    CHECK(longest.size() == 103 && longest.size() <= (size_t)LINE_MAX);
    rms0 = rms2 = 0;

    // The pots: one at a time, only when asked, and the line names what was sent.
    writes = 0;
    CHECK(send("c").find(", pot c ? (") != std::string::npos && writes == 0);
    CHECK(send("1").find(", pot c 128 (") != std::string::npos && code[1] == 128 && code[0] == 256);
    CHECK(send("6").find(", pot c 64 (") != std::string::npos && code[1] == 64 && code[0] == 256);
    CHECK(send("v").find(", pot v 256 (") != std::string::npos && writes == 2);
    CHECK(send("6").find(", pot v 64 (") != std::string::npos && code[0] == 64 && code[1] == 64);
    CHECK(send("1").find(", pot v 128 (") != std::string::npos && code[0] == 128 && code[1] == 64);
    CHECK(send("c2").find(", pot c 256 (") != std::string::npos && code[1] == 256 && code[0] == 128);
    CHECK(writes == 5 && !badWrite);
    CHECK(send("\r\n0379xVC").find(", pot c 256 (") != std::string::npos && writes == 5);
    CHECK(hostLevel[CS_V] == HIGH && hostLevel[CS_C] == HIGH);

    // Released: green once the line has been high for the debounce time.
    hostLevel[STOP] = HIGH;
    run(20);
    CHECK(led(50, 0, 0));
    run(20);
    CHECK(led(0, 25, 0));
    CHECK(run(1000).compare(0, 8, "D2=1 A0 ") == 0);
    // Pressed: red in the same pass.
    hostLevel[STOP] = LOW;
    loop();
    CHECK(led(50, 0, 0));

    // A full transmit buffer: no wait and no half a line.
    Serial.room = LINE_MAX - 1;
    CHECK(run(3000).empty());
    Serial.room = 127;
    CHECK(values(run(1000)));
    return checkReport("test_firmware");
}
