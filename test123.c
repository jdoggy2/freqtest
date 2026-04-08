/* 
project:  
 */

#include "ti_msp_dl_config.h"
#include <math.h>
#include <stdint.h>
#include "dac80508header.h"


#define NUM_CHANNELS  8
#define TABLE_SIZE    256
#define SAMPLE_RATE   10000    // 10kHz 
//* ============================================================ timer/counter 
volatile uint32_t isrCount = 0;
// ============================================================ coil freqs
float freqs[NUM_CHANNELS] = {
    20500.0f, 21500.0f, 22500.0f, 23500.0f,
    24500.0f, 25500.0f, 26500.0f, 27500.0f
};
// ============================================================ Sine LUT and DDS
uint16_t sineTable[TABLE_SIZE];
typedef struct
{
    uint32_t phase;
    uint32_t step;
} 

DDS_t;
DDS_t dds[NUM_CHANNELS];

// ============================================================ Sine: 2*pi*(0-255) /255
void genSineTable(void)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        float angle = (2.0f * 3.14159265f * (float)i) / (float)TABLE_SIZE;
        float s     = (sinf(angle) + 1.0f) * 0.5f;
        sineTable[i] = (uint16_t)(s * 65535.0f);
    }
}

void init_DDS(void)
{
    for (int i = 0; i < NUM_CHANNELS; i++)
    {
        dds[i].phase = 0;
        dds[i].step  = (uint32_t)(
            (freqs[i] * (float)(1ULL << 32)) / (float)SAMPLE_RATE //?
        );
    }
}
// ============================================================ DAC init
void DAC80508_init(void)
{
    DAC80508_WRITE(DAC80508_REG_TRIGGER, dacSOFTRESET_VAL);  // set 0x05 = 10
    for (volatile int i = 0; i < 10000; i++);
    DAC80508_WRITE(DAC80508_REG_SYNC,    0x0000);           // set 0x02 = 0 
    DAC80508_WRITE(DAC80508_REG_GAIN,    0x01FF);           // set 0x04 =  gain

    // set all outputs at midscale (1.25V = zero field)
    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++)
        dacSetChannel(ch, 32768);                       // set all channels to mid 
}

// ============================================================ Timer ISR — runs at SAMPLE_RATE Hz Advances all 8 DDS accumulators and writes DAC
void myTIMER_INST_IRQHandler(void)
{
    isrCount++; 
    LED_ON(); 
   
    for (int i = 0; i < NUM_CHANNELS; i++)
    {
        dds[i].phase += dds[i].step;
        uint8_t  idx   = (uint8_t)(dds[i].phase >> 24);
        dacSetChannel((uint8_t)i, sineTable[idx]);
    }

    DL_Timer_clearInterruptStatus(
        myTIMER_INST,
        DL_TIMER_INTERRUPT_ZERO_EVENT
    );
     LED_OFF();
}

// ============================================================ Main 
int main(void)
{
    SYSCFG_DL_init();
    DAC80508_init();
    genSineTable();
    init_DDS();
    NVIC_EnableIRQ(myTIMER_INST_INT_IRQN); 
    DL_Timer_startCounter(myTIMER_INST);    

    while (1)
    {
        __WFI();                            //sleep
    }
}

