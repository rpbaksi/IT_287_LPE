# Running the MARS Cipher on ESP32-C6
This README provides instructions for setting up and running the MARS encryption benchmark on an ESP32-C6 Dev Module using the Arduino IDE. 

## To run: 

Place all files in same directory

Format the Arduino IDE to the following: 
1. Tools -> Board -> ESP32 Arduino -> ESP32C6 Dev Module
2. Tools -> USB CDC On Boot -> Enabled
3. Serial Monitor -> 115200 baud

## Customizing the Benchmark
### To test different key sizes: <br>
Edit the .ino file and modify the following line: <br>
<strong>#define KEY_BITS x </strong><br>
Replace x with your desired size (supports 128, 192, 256)<br>

### To change iteration number <br>
Edit the .ino and update the following line: <br>
<strong>const uint32_t NUM_ITER = xUL </strong> <br>
replace x with number of iterations you'd like to run <br>
