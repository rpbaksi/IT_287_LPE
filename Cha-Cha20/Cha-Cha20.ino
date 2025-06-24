#include <Arduino.h>
#include <string.h>
#include <stdlib.h>
#include "chacha20.h"   // Must define struct chacha20_context, chacha20_init_context(), chacha20_xor()

// Define test parameters
#define BUFFER_SIZE  128        // Test buffer size (128 bytes)
#define NUM_LOOPS    1000000    // Number of encrypt+decrypt iterations

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Starting ChaCha20 Test for 1,000,000 encrypt+decrypt iterations");

  // Prepare plaintext and pad it to BUFFER_SIZE
  const char *input_message =
    "I am honored to be with you today at your commencement from one of the "
    "finest universities in the world. I never graduated from college. Truth "
    "be told, this is the closest I've ever gotten to a college graduation. "
    "Today I want to tell you three stories from my life. That's it. No big "
    "deal. Just three stories. The first story is about connecting the dots. "
    "I dropped out of Reed College after the first 6 months, but then stayed "
    "around as";
  size_t input_len  = strlen(input_message);
  size_t padded_len = ((input_len + BUFFER_SIZE - 1) / BUFFER_SIZE) * BUFFER_SIZE;

  uint8_t *plaintext  = (uint8_t*)malloc(padded_len);
  uint8_t *ciphertext = (uint8_t*)malloc(padded_len);

  memset(plaintext,  0, padded_len);
  memcpy(plaintext, input_message, input_len);

  // 256-bit key + 96-bit nonce (all zero for test)
  uint8_t key[32]   = {0};
  uint8_t nonce[12] = {0};

  // One-time init (key schedule)
  struct chacha20_context ctx;
  chacha20_init_context(&ctx, key, nonce, 0);

  // Quick correctness check (untimed)
  memcpy(ciphertext, plaintext, padded_len);
  chacha20_xor(&ctx, ciphertext, padded_len);      // encrypt
  chacha20_init_context(&ctx, key, nonce, 0);
  chacha20_xor(&ctx, ciphertext, padded_len);      // decrypt
  ((char*)ciphertext)[input_len] = '\0';
  Serial.print("Decrypted Message: ");
  Serial.println((char*)ciphertext);

  // Timed loop: encrypt + decrypt per iteration
  unsigned long t0 = micros();
  for (int i = 0; i < NUM_LOOPS; i++) {
    // ENCRYPT: reset counter & position
    ctx.state[12] = 0;      // zero the 32-bit block counter
    ctx.position   = 64;    // force new keystream block
    memcpy(ciphertext, plaintext, padded_len);
    chacha20_xor(&ctx, ciphertext, padded_len);

    // DECRYPT: same reset, then XOR again
    ctx.state[12] = 0;
    ctx.position   = 64;
    chacha20_xor(&ctx, ciphertext, padded_len);
  }
  unsigned long elapsed = micros() - t0;
  Serial.print("Total Time (ms) for ");
  Serial.print(NUM_LOOPS);
  Serial.print(" enc+dec: ");
  Serial.println(elapsed / 1000.0, 6);

  free(plaintext);
  free(ciphertext);
}

void loop() {
  // nothing
}
