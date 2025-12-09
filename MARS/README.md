# Mars Cipher
This repository contains a compact, portable C implementtion of the MARS block cipher on the STM32 Nucleo-L432KC, ESP32-C6 and the Raspberry Pi Pico-2W microcontrollers. 

The core encryption lives in mars.c and mars.h and is fully platform-independent. Each board has its own small .ino sketch that wraps the cipher in a benchmark and prints throughput over the serial monitor. 

## Algorithm Overview
MARS is a hybrid design that combines the following: 
* Fixed S-boxes
* ARX (Add-Rotate-Xor) operations
* Multiplications modulo
* Key whitening and nonlinear mixing layers

Higl-level structure for each 128-bit block:
1. Input whitening
* The 128-bit plaintext block is split into four 32-bit words
* Each word is added (32-bit modular addition) to a corresponding subkey
2. Forward mixing (8 rounds)
* Four-word state is mixed using S-box lookups, rotations, XOR and addition
* This spreads each input word's influence across all four words before the core rounds
3. Cryptograpic core (16 rounds)
* The main non-linear part of MARS.
* Each round:
  * Forms an intermediate value <strong>m = A + k1</strong> and rotates/multiplies <strong>A</strong> by another key <strong>k2</strong>
  * Uses m to index a 
