To run: 

Place all files in same directory

Format the Arduino IDE to the following: 
1. Tools -> Board -> STM32 MCU based boards -> Nucleo-32
2. Tools -> Debug symbols and core logs -> None
3. Tools -> Board part number -> Nucleo L432KC
4. Tools -> C Runtime Library -> Newlib Nano (default)
5. Tools -> Upload method -> STM32CubeProgrammer (SWD)
6. Tools -> USB support (if available) -> None
7. Tools -> U(S)ART support -> Enabled (generic 'Serial')
8. Tools -> USB speed (if available): -> Low/Full Speed

Customizing the Benchmark
To test different key sizes:
Edit the .ino file and modify the following line: 
#define KEY_BITS x
Replace x with your desired size (supports 128, 192, 256)

To change iteration number
Edit the .ino and update the following line: 
const uint32_t NUM_ITER = xUL
replace x with number of iterations you'd like to run
