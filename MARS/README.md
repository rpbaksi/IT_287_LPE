# Mars Cipher
This repository contains a compact, portable C implementtion of the MARS block cipher on the STM32 Nucleo-L432KC, ESP32-C6 and the Raspberry Pi Pico-2W microcontrollers. 

The core encryption lives in mars.c and mars.h and is fully platform-independent. Each board has its own small .ino sketch that wraps the cipher in a benchmark and prints throughput over the serial monitor. 

## Algorithm Overview
Mars is a hybrid design that combines the following: 
* Fixed S-boxes
* ARX (Add-Rotate-Xor) operations
* Multiplications modulo
* Key whitening and nonlinear mixing layers
