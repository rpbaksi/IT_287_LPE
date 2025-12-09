# Running the MARS Cipher on STM32 (Nucleo L432KC)
This README provides instructions for setting up and running the MARS encryption benchmark on an STM32 Nucleo L432KC board using the Arduino IDE. 

## To run: 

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
9. Serial Monitor -> 115200 baud

## Customizing the Benchmark
### To test different key sizes: <br>
Edit the .ino file and modify the following line: <br>
<strong>#define KEY_BITS x </strong><br>
Replace x with your desired size (supports 128, 192, 256)<br>

### To change iteration number <br>
Edit the .ino and update the following line: <br>
<strong>const uint32_t NUM_ITER = xUL </strong> <br>
replace x with number of iterations you'd like to run <br>
