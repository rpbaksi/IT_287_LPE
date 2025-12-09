To run: 

Place all files in same directory

Tools -> Board -> STM32 MCU based boards -> Nucleo-32
Tools -> Debug symbols and core logs -> None
Tools -> Board part number -> Nucleo L432KC
Tools -> C Runtime Library -> Newlib Nano (default)
Tools -> Upload method -> STM32CubeProgrammer (SWD)
Tools -> USB support (if available) -> None
Tools -> U(S)ART support -> Enabled (generic 'Serial')
Tools -> USB speed (if available): -> Low/Full Speed

To test different key sizes
.ino
#define KEY_BITS x

To change iteration number
.ino 
const uint32_t NUM_ITER = x
