# Running the MARS Cipher on Raspberry Pi Pico2W
This README provides instructions for setting up and running the MARS encryption benchmark on the Raspberry Pi Pico2W using the Arduino IDE. 

## To run: 

Place all files in same directory

## Customizing the Benchmark
### To test different key sizes: <br>
Edit the .ino file and modify the following line: <br>
<strong>#define KEY_BITS x </strong><br>
Replace x with your desired size (supports 128, 192, 256)<br>

### To change iteration number <br>
Edit the .ino and update the following line: <br>
<strong>const uint32_t NUM_ITER = xUL </strong> <br>
replace x with number of iterations you'd like to run <br>
