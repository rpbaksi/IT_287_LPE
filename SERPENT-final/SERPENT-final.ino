#include <Arduino.h> 

#include <string.h> 

#include <stdlib.h> 

#include <stdint.h>  // Add explicit integer types 

#include "serpent.h"   // Ensure serpent.h, serpent.c, and serpentsboxes.c are in the same folder 

 

// Define test parameters 

#define BLOCK_SIZE 16          // 128-bit blocks (16 bytes) 

//change for bit testing (128, 192, 256)
#define KEY_BITS 256           // 256-bit key 

#define NUM_LOOPS 1000000       // Number of iterations for testing 

 

void setup() { 

  Serial.begin(115200); 

  delay(2000); // Wait for serial to initialize 

 

  Serial.println("Starting Serpent-256 Test"); 

 

  // Define a test message (plain text) 

  const char *input_message = 

    "I am honored to be with you today at your commencement from one of the " 

    "finest universities in the world. I never graduated from college. Truth " 

    "be told, this is the closest I've ever gotten to a college graduation. " 

    "Today I want to tell you three stories from my life. That's it. No big " 

    "deal. Just three stories. The first story is about connecting the dots. " 

    "I dropped out of Reed College after the first 6 months, but then stayed " 

    "around as"; 

 

  size_t input_len = strlen(input_message); 

  // Pad length to a multiple of 16 bytes 

  size_t padded_len = ((input_len + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE; 

 

  // Allocate buffers for plaintext, ciphertext, and decrypted text 

  uint8_t *input     = (uint8_t *) malloc(padded_len); 

  uint8_t *encrypted = (uint8_t *) malloc(padded_len); 

  uint8_t *decrypted = (uint8_t *) malloc(padded_len); 

 

  if (!input || !encrypted || !decrypted) { 

    Serial.println("Memory allocation failed!"); 

    while (1); 

  } 

 

  // Copy message into input buffer and pad with zeros 

  memset(input, 0, padded_len); 

  memcpy(input, input_message, input_len); 

 

  // Initialize the Serpent cipher in ECB mode. 

  cipherInstance cipherI; 

  keyInstance keyI; 

   

  // For ECB mode, IV is not used so we pass an empty string. 

  if (cipherInit(&cipherI, MODE_ECB, (char*)"") <= 0) { 

    Serial.println("cipherInit() failed."); 

    while (1); 

  } 

   

  // Define a 256-bit key in hexadecimal format (64 hex characters) 

  const char *keyString = "0000000000000000000000000000000000000000000000000000000000000000"; 

  if (makeKey(&keyI, DIR_ENCRYPT, KEY_BITS, (char *)keyString) <= 0) { 

    Serial.println("makeKey() failed."); 

    while (1); 

  } 

 

  // Process each block: encrypt then decrypt. 

  for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) { 

    // Encrypt block 

    if (blockEncrypt(&cipherI, &keyI, input + i, 128, encrypted + i) <= 0) { 

      Serial.println("blockEncrypt() failed."); 

      while (1); 

    } 

    // Decrypt block 

    if (blockDecrypt(&cipherI, &keyI, encrypted + i, 128, decrypted + i) <= 0) { 

      Serial.println("blockDecrypt() failed."); 

      while (1); 

    } 

  } 

 

  // Null-terminate the decrypted output at the original message length 

  decrypted[input_len] = '\0'; 

 

  // Print the decrypted message to verify correctness 

  Serial.print("Decrypted Message: "); 

  Serial.println((char*)decrypted); 

 

  // Benchmark: Run encryption and decryption NUM_LOOPS times 

  uint32_t startTime = micros(); 

  for (int loop = 0; loop < NUM_LOOPS; loop++) { 

    for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) { 

      if (blockEncrypt(&cipherI, &keyI, input + i, 128, encrypted + i) <= 0) { 

        Serial.println("blockEncrypt() failed during benchmark."); 

        while (1); 

      } 

      if (blockDecrypt(&cipherI, &keyI, encrypted + i, 128, decrypted + i) <= 0) { 

        Serial.println("blockDecrypt() failed during benchmark."); 

        while (1); 

      } 

    } 

  } 

  uint32_t totalTime = micros() - startTime; 

  Serial.print("Total Time (ms) for "); 

  Serial.print(NUM_LOOPS); 

  Serial.print(" iterations: "); 

  Serial.println(totalTime / 1000.0, 6);   

 

  // Free allocated buffers 

  free(input); 

  free(encrypted); 

  free(decrypted); 

} 

 

void loop() { 

  // Nothing to do here. 

} 

 
