This repository contains the source code of the following ciphers: AES, RC6, Serpent, Cha-Cha20, Simon, Speck, Twofish, along with a testing hardness (.ino file) for each cipher. The cipher folders with no MCU names indicate cross compatibility across all three of the MCUs. The cipher folders with MCU names indicate that cipher's code will only work on the named MCU in the folder name. 

Steps to get your environment set up:

1. Install Arduino IDE: https://www.arduino.cc/en/software

2. After configuration, go to File -> Preferences

3. Paste the following into Additional boards manager URL's:

http://arduino.esp8266.com/stable/package_esp8266com_index.json,https://dl.espressif.com/dl/package_esp32_index.json,https://espressif.github.io/arduino-esp32/package_esp32_index.json,https://github.com/earlephilhower/arduino-pico/releases/download/2.6.1/package_rp2040_index.json,https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json,https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.jsonontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json,https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json,https://raw.githubuserchttps://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json,https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

4. Download driver for ESP 32: https://www.silabs.com/documents/public/software/

5. Go to Library Manager inside Arduino IDE and download AESLib for access to AES module

6: Copy code from GitHub for each device to run

Notes:

STM 32:
- Choose STM 32 L4 series
- should run with no issue, use RST button to rerun code

ESP 32 
- Choose ESP Dev Module
- should run with no issue, use RST button to rerun code

Pico 2
- Should auto recognize if not, select Pico 2 board
- Code has to be pushed to the device if you do not have a loop in place
