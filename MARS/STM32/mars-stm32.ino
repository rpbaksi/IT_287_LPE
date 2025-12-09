// Target: NUCLEO-L432KC 
// Make sure mars.c and mars.h are in the same sketch folder.

#include <Arduino.h>
#include <string.h>
#include <stdlib.h>
#include "mars.h"

//change for bit testing (128, 192, 256)
#define KEY_BITS 128

// 128-bit key
#if KEY_BITS == 128
const uint8_t KEY[] = {
  0x00, 0x01, 0x02, 0x03,
  0x04, 0x05, 0x06, 0x07,
  0x08, 0x09, 0x0A, 0x0B,
  0x0C, 0x0D, 0x0E, 0x0F
};

// 192-bit key
#elif KEY_BITS == 192
const uint8_t KEY[] = {
  0x00, 0x01, 0x02, 0x03,
  0x04, 0x05, 0x06, 0x07,
  0x08, 0x09, 0x0A, 0x0B,
  0x0C, 0x0D, 0x0E, 0x0F,
  0x10, 0x11, 0x12, 0x13,
  0x14, 0x15, 0x16, 0x17   
};

// 256-bit key
#elif KEY_BITS == 256
const uint8_t KEY[] = {
  0x00, 0x01, 0x02, 0x03,
  0x04, 0x05, 0x06, 0x07,
  0x08, 0x09, 0x0A, 0x0B,
  0x0C, 0x0D, 0x0E, 0x0F,
  0x10, 0x11, 0x12, 0x13,
  0x14, 0x15, 0x16, 0x17,
  0x18, 0x19, 0x1A, 0x1B,
  0x1C, 0x1D, 0x1E, 0x1F   
};

#else
#error "Unsupported KEY_BITS)
#endif

const uint8_t IV[MARS_BLOCK_SIZE] = {
  0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00
};

const char PLAINTEXT[] = "I am honored to be with you today at your commencement from one of the finest universities in the world. I never graduated from college. Truth be told, this is the closest I've ever gotten to a college graduation. Today I want to tell you three stories from my life. That's it. No big deal. Just three stories. The first story is about connecting the dots. I dropped out of Reed College after the first 6 months, but then stayed around as";

// Number of CBC encrypt+decrypt iterations (CHANGE TO 1 MILLION)
const uint32_t NUM_ITER = 1000000UL;

static void printBlockHex(const uint8_t *data, size_t len) {
  for (size_t i = 0; i < len; ++i) {
    if (data[i] < 0x10) Serial.print('0');
    Serial.print(data[i], HEX);
    Serial.print(' ');
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; 
  }

  delay(100);
  Serial.println();
  Serial.println("MARS benchmark on STM32 - NUCLEO-L432KC");

  Serial.println("Key size (bits): ");
  Serial.print(8 * sizeof(KEY));

  mars_init_key(KEY, sizeof(KEY));

  size_t msgLen = strlen(PLAINTEXT);
  Serial.println("Message length (bytes): ");
  Serial.print(msgLen);

  if (msgLen == 0) {
    Serial.println("PLAINTEXT is empty. Paste your text into PLAINTEXT[] and re-upload.");
    return;
  }

  // Compute PKCS#7 padded length (multiple of 16)
  size_t paddedLen = ((msgLen / MARS_BLOCK_SIZE) + 1) * MARS_BLOCK_SIZE;
  Serial.print("Padded length (bytes): ");
  Serial.println(paddedLen);

  // Allocate buffers
  uint8_t *padded = (uint8_t *)malloc(paddedLen);
  uint8_t *cipher = (uint8_t *)malloc(paddedLen);
  uint8_t *decrypted = (uint8_t *)malloc(paddedLen);

  if (!padded || !cipher || !decrypted) {
    Serial.println("Memory allocation failed.");
    return;
  }

  // Copy plaintext into padded buffer and apply PKCS#7 padding
  memcpy(padded, PLAINTEXT, msgLen);
  uint8_t padVal = (uint8_t)(paddedLen - msgLen);
  for (size_t i = msgLen; i < paddedLen; ++i) {
    padded[i] = padVal;
  }

  // Temp block for CBC chaining
  uint8_t block[16];
  uint8_t ivEnc[16];
  uint8_t ivDec[16];

  // Benchmark encrypt+decrypt NUM_ITER times
  uint32_t tStart = millis();

  for (uint32_t iter = 0; iter < NUM_ITER; ++iter) {
    // CBC ENCRYPT
    memcpy(ivEnc, IV, MARS_BLOCK_SIZE);

    for (size_t offset = 0; offset < paddedLen; offset += MARS_BLOCK_SIZE) {
      // XOR with IV / previous ciphertext
      for (size_t i = 0; i < MARS_BLOCK_SIZE; ++i) {
        block[i] = padded[offset + i] ^ ivEnc[i];
      }

      // Encrypt block
      mars_encrypt_block(block, &cipher[offset]);

      // Update IV
      memcpy(ivEnc, &cipher[offset], MARS_BLOCK_SIZE);
    }

    // CBC DECRYPT
    memcpy(ivDec, IV, MARS_BLOCK_SIZE);

    for (size_t offset = 0; offset < paddedLen; offset += MARS_BLOCK_SIZE) {
      // Decrypt block
      mars_decrypt_block(&cipher[offset], block);

      // XOR with IV / previous ciphertext
      for (size_t i = 0; i < MARS_BLOCK_SIZE; ++i) {
        decrypted[offset + i] = block[i] ^ ivDec[i];
      }

      // Update IV
      memcpy(ivDec, &cipher[offset], MARS_BLOCK_SIZE);
    }
  }

  uint32_t tEnd = millis();
  uint32_t elapsed = tEnd - tStart;

  Serial.println("Total time for CBC encrypt+decrypt iterations (ms):");
  Serial.println(elapsed);

  // Total bytes processed 
  uint32_t totalBytes = (uint32_t)paddedLen * NUM_ITER;
  Serial.print("Total bytes processed: ");
  Serial.println(totalBytes);

  // Approx throughput in bytes/s
  float throughput = 0.0f;
  if (elapsed > 0) {
    throughput = (float)totalBytes * 1000.0f / (float)elapsed;
  }
  Serial.print("Approx throughput: ");
  Serial.print(throughput, 2);
  Serial.println(" bytes/s");

  // Check correctness: decrypted should match padded (original + PKCS#7 padding)
  bool same = true;
  for (size_t i = 0; i < paddedLen; ++i) {
    if (decrypted[i] != padded[i]) {
      same = false;
      break;
    }
  }

  Serial.print("Decrypted == original (with padding): ");
  Serial.println(same ? "YES" : "NO");

  // Print first 16 bytes of ciphertext
  Serial.print("Ciphertext[0..15]: ");
  printBlockHex(cipher, 16);

  free(padded);
  free(cipher);
  free(decrypted);
}

void loop() {

}

