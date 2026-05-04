/*
 * finalFreq.c — 8-channel DDS sine generator
 * MSPM0G3507 LQFP-64 + DAC80508MC
 *
 * 32-bit DDS phase accumulator
 * step = freq * 2^32 / Fs
 * Top 8 bits of 32-bit accumulator index 256-entry LUT
 */
#include "ti_msp_dl_config.h"
#include <math.h>
#include <stdint.h>
#include "dacINIT.h"

#define SINE_N        256u
#define SINE_AMPL     1.0f
#define MID_CODE      32768u
#define SAMPLE_DELAY  160u
#define NUM_CHANNELS  8
#define ACTUAL_FS  45455.0f


volatile uint32_t dbg_loopCount = 0;
volatile uint16_t dbg_lastVal0  = 0;
volatile uint8_t  dbg_idx0      = 0;

/* Target frequencies */
static const float freqs[NUM_CHANNELS] = {
    20000.0f, 21000.0f, 22000.0f, 23000.0f,
    24000.0f, 25000.0f, 26000.0f, 27000.0f
};

/* 32-bit DDS */
typedef struct { uint32_t phase, step; } DDS_t;
static DDS_t dds[NUM_CHANNELS];

static void init_DDS(void)
{
    for (int i = 0; i < NUM_CHANNELS; i++)
    {
        dds[i].phase = 0;
        dds[i].step  = (uint32_t)((freqs[i] * 4294967296.0f) / ACTUAL_FS);
    }
}

static uint16_t sine_lut[SINE_N];

static void build_sine(void)
{
    for (uint32_t i = 0; i < SINE_N; i++)
    {
        float s = sinf(2.0f * 3.1415926f * (float)i / (float)SINE_N);
        float x = (float)MID_CODE + s * (SINE_AMPL * 32767.0f);
        if (x < 0.0f)     x = 0.0f;
        if (x > 65535.0f) x = 65535.0f;
        sine_lut[i] = (uint16_t)(x + 0.5f);
    }
}

int main(void)
{
    SYSCFG_DL_init();

    DAC_CLR_HIGH();
    delay_cycles(32000u);
    delay_cycles(320000u);

    DAC80508_soft_reset();
    delay_cycles(320000u);

    DAC_CLR_HIGH();
    delay_cycles(32000u);

    DAC80508_write_reg(DAC80508_REG_CONFIG, 0x0000u);
    DAC80508_write_reg(DAC80508_REG_GAIN,   0x01FFu);
    DAC80508_write_reg(DAC80508_REG_SYNC,   0x0000u);

    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++)
        dacSetChannel(ch, MID_CODE);

    build_sine();
    init_DDS();

    ledON();

    while (1)
    {
        dbg_loopCount++;

        for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++)
        {
            dds[ch].phase += dds[ch].step;
            uint8_t  idx = (uint8_t)(dds[ch].phase >> 24);
            uint16_t val = sine_lut[idx];
            dacSetChannel(ch, val);
            if (ch == 0) { dbg_lastVal0 = val; dbg_idx0 = idx; }
        }

        if ((dbg_loopCount % 500) == 0)
            DL_GPIO_togglePins(gpioLED_PORT, gpioLED_LED1_PIN);

        delay_cycles(SAMPLE_DELAY);
    }
}