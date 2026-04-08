## Example Summary

Empty project using DriverLib.
This example shows a basic empty project using DriverLib with just main file
and SysConfig initialization.

## Peripherals & Pin Assignments

| Peripheral | Pin | Function |
| --- | --- | --- |
| DEBUGSS | PA20 | Debug Clock |
| DEBUGSS | PA19 | Debug Data In Out |


## CONFIGURED Peripherals & Pin Assignments
| MCU PIN | DAC Pin | XXX |
| --- | --- | --- |
| PB9/61 | SCLK | XXX |
| PB8 | PICO/MOSI/SDI |XXX|
| PB7 | POCI/MISO/SDO |XXX|
| PB6 | UNUSED CS |CONNECT TO BOARD AS NORMAL|
| PA28 | CS GPIO |CONNECT TO DAC SYNC|
| PA1 | led |---|

## SYSCONFIG
| peripheral | function | enabled |
| --- | --- | --- |
| GPIO | gpioLED==pa1 | cleared |
| gpio | gpioCS==pa28 | set high |
| sysctl | --- | use clock tree. |
| SPI | mode 1  | cpol= low, | cpha= 2nd edge, frame = 8.|
| TIMER | --- | mode = periodic up, period(T) = 100 us, bit= 16mhzhz |









|bit rate = 160,000 hz
|timer = periodic up counting = 100us

## BoosterPacks, Board Resources & Jumper Settings


| Pin | Peripheral | Function | LaunchPad Pin | LaunchPad Settings |
| --- | --- | --- | --- | --- |
| PA20 | DEBUGSS | SWCLK | N/A | <ul><li>PA20 is used by SWD during debugging<br><ul><li>`J101 15:16 ON` Connect to XDS-110 SWCLK while debugging<br><li>`J101 15:16 OFF` Disconnect from XDS-110 SWCLK if using pin in application</ul></ul> |
| PA19 | DEBUGSS | SWDIO | N/A | <ul><li>PA19 is used by SWD during debugging<br><ul><li>`J101 13:14 ON` Connect to XDS-110 SWDIO while debugging<br><li>`J101 13:14 OFF` Disconnect from XDS-110 SWDIO if using pin in application</ul></ul> |

### Device explanation
/* ============================================================ write to dac frame
   SPI write — 24-bit frame: 8-bit address + 16-bit data
   CS low -> 3 bytes -> wait idle -> CS high
   LDAC tied to GND so output updates on CS rising edge
 enable output at out0

   Write one DAC channel
   ch 0-7, code 0x0000-0xFFFF
   0x0000 = 0V (GND)
   0x8000 = 1.25V (midscale, zero current through coil)
   0xFFFF = 2.5V (full scale)

   ISR fires
  → dacSetChannel(0, sineTable[idx])
      → DAC80508_WRITE(0x08, sineTable[idx])
          → CS low
          → send 0x08 (register: CH0)
          → send high byte of voltage
          → send low byte of voltage
          → wait for SPI done
          → CS high  ← DAC output updates here


