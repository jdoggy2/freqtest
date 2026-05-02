/*
 * finalFreq.c — single channel triangle wave test
 * Just output a slow triangle wave on CH0 to confirm DAC is alive
 */
#include "ti_msp_dl_config.h"
#include <stdint.h>
#include "dacINIT.h"

int main(void)
{
    
    SYSCFG_DL_init();
    // In main, before SYSCFG_DL_init():
// Toggle CLR pin instead — see if PB6 or PB7 moves on scope
DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_7);  // pull CLR low
delay_cycles(3200000u);                    // 100ms — easy to catch on scope
DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_7);


    DAC80508_soft_reset();
    delay_cycles(320000u);      /* 10ms after reset */
    
    DAC80508_write_reg(DAC80508_REG_CONFIG, 0x0000u);
    DAC80508_write_reg(DAC80508_REG_GAIN,   0x06FFu);
    DAC80508_write_reg(DAC80508_REG_SYNC,   0x0000u);

    ledON();

    uint16_t val = 0;
    int16_t  step = 256;   /* ramp step size — bigger = faster */

    while (1)
    {
        /* write same value to all 8 channels so any output shows it */
        for (uint8_t ch = 0; ch < 8; ch++)
            dacSetChannel(ch, val);

        val += step;

        /* reverse at rails */
        if (val >= 0xFF00u) { val = 0xFF00u; step = -256; }
        if (val <= 0x0000u) { val = 0x0000u; step =  256; }

        delay_cycles(3200u);   /* pacing delay */
    }
}