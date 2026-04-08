
#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#ifndef dacheader
#define dacheader
#include "ti_msp_dl_config.h"
#include <stdint.h>

//* ============================================================DAC80508 Register Map
#define DAC80508_REG_NOP      0x00
#define DAC80508_REG_DEVID    0x01
#define DAC80508_REG_SYNC     0x02
#define DAC80508_REG_CONFIG   0x03
#define DAC80508_REG_GAIN     0x04
#define DAC80508_REG_TRIGGER  0x05
#define DAC80508_REG_BRDCAST  0x06
#define DAC80508_REG_STATUS   0x07
#define DAC80508_REG_DAC0     0x08
#define DAC80508_REG_DAC1     0x09
#define DAC80508_REG_DAC2     0x0A
#define DAC80508_REG_DAC3     0x0B
#define DAC80508_REG_DAC4     0x0C
#define DAC80508_REG_DAC5     0x0D
#define DAC80508_REG_DAC6     0x0E
#define DAC80508_REG_DAC7     0x0F

//* ============================================================DAC80508 mode
#define dacTRIGGERLDAC    (1u << 4)
#define dacSOFTRESET_VAL  (0x000Au) //10

// ============================================================ cs = PA28 
#define DAC_CS_PORT  GPIOA
#define DAC_CS_PIN   DL_GPIO_PIN_28
#define DAC_CS_LOW()   DL_GPIO_clearPins(DAC_CS_PORT, DAC_CS_PIN)
#define DAC_CS_HIGH()  DL_GPIO_setPins(DAC_CS_PORT,   DAC_CS_PIN)


// ============================================================ led gpio = pa1
#define LED_ON()    DL_GPIO_setPins(gpioLED_PORT, gpioLED_LED1_PIN)
#define LED_OFF()   DL_GPIO_clearPins(gpioLED_PORT, gpioLED_LED1_PIN)
#define LED_TOGGLE() DL_GPIO_togglePins(gpioLED_PORT, gpioLED_LED1_PIN) 

// ============================================================ write to dac frame
static inline void DAC80508_WRITE(uint8_t addr, uint16_t data)
{
    DAC_CS_LOW();
    DL_SPI_transmitData8(mySPI_INST, addr & 0x1Fu);
    DL_SPI_transmitData8(mySPI_INST, (data >> 8) & 0xFFu);
    DL_SPI_transmitData8(mySPI_INST,  data       & 0xFFu);
    while (DL_SPI_isBusy(mySPI_INST)) {}
    DAC_CS_HIGH();
}

// ============================================================ set channel at code
static inline void dacSetChannel(uint8_t ch, uint16_t code)
{
    DAC80508_WRITE(
        (uint8_t)(DAC80508_REG_DAC0 + (ch & 0x07u)),
        code
    );
}

#endif /* dacheader */

