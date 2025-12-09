# Mars Cipher
This repository contains a compact, portable C implementtion of the MARS block cipher on the STM32 Nucleo-L432KC, ESP32-C6 and the Raspberry Pi Pico-2W microcontrollers. 

The core encryption lives in mars.c and mars.h and is fully platform-independent. Each board has its own small .ino sketch that wraps the cipher in a benchmark and prints throughput over the serial monitor. This implementation supports 128-, 192-, and 256-bit keys. 

## Algorithm Overview
MARS is a hybrid design that combines the following: 
* Fixed S-boxes
* ARX (Add-Rotate-Xor) operations
* Multiplications modulo
* Key whitening and nonlinear mixing layers

### Higl-level structure for each 128-bit block:
1. <strong>Input Whitening</strong> <br>
The plaintext block is first mixed with several subkeys derived from the user-supplied key. Whitening introduces early key dependence before any non-linear transformation occurs, making simple attacks more difficult.
2. <strong>Forward Mixing Layer (8 rounds)</strong> <br>
The block passes through a series of data-dependent mixing operations.
   * These operations use rotations, XORs, and S-box lookups.
   * The purpose is to quickly diffuse input differences and introduce nonlinearlity before the core rounds.
3. <strong>Core Cryptographic Rounds (16 rounds)</strong> <br>
The core cryptographic rounds is a sequence of multiplicative and additive transformations, non-linear substitutions, and data-dependent rotations.
   * These rounds alternate how the internal words interact, ensuring that influence spreads across the entire block. 
   * This stage provides the majority of MAR's security against differential, linear and algebraic attacks.
4. <strong>Backward Mixing Layer (8 rounds)</strong> <br>
A second mixing layer mirrors the forward mixing layer but is appled in reverse direction.
   * This balances diffusion across the block, ensuring that every output bit depends on every input bit in a complex, non-linear way.
5. <strong>Output Whitening</strong> <br>
The transformed block is mixed again with another set of key-derived values before being emitted as ciphertext
   * This final layer prevents attackers from isolating the effect of the main round function.
<br>
Encryption and decryption share the same overall structure, with the mixing and core operations inverted and applied in reverse order. 

### Key Schedule Overview
MARS does not regenerate S-boxes based on they key. Instead, it uses a fixed, 512-entry S-box defined by the designers. 
<br>
<br>Key dependence is introduced through a multi-stage key schedule:
* The user key is expanded into 40 internal subkeys.
* The expansion process includes:
   * Linear transformations
   * Rotational diffusion steps
   * Nonlinear S-box-based "stirring rounds"
   * Additional masking adjustments to enforece structure on certain subkeys
This multi-layer schedule ensures that:
* Small changes in the key produce large, unpredictable changes in subkeys
* The expanded key heavily influences every stage of encryption and decrpytion

