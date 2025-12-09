#include <Arduino.h>
#include <AESLib.h>
#include <string.h>
#include <stdlib.h>

// =====================
//  SELECT VARIANT HERE
// =====================
// Uncomment exactly ONE:

#define AES_128
//#define AES_192
// #define AES_256

#define NUM_ITERATIONS 1000000
#define BLOCK_SIZE 16

// ----------------------
//  Keys per variant
// ----------------------
#if defined(AES_128)
  // 128-bit key (16 bytes)
  const size_t KEY_BYTES = 16;
  const int KEY_BITS = 128;
  unsigned char key[16] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
    0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b,
    0x0c, 0x0d, 0x0e, 0x0f
  };

#elif defined(AES_192)
  // 192-bit key (24 bytes)
  const size_t KEY_BYTES = 24;
  const int KEY_BITS = 192;
  unsigned char key[24] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
    0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b,
    0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x11,
    0x12, 0x13, 0x14, 0x15, 0x16, 0x17
  };

#elif defined(AES_256)
  // 256-bit key (32 bytes)
  const size_t KEY_BYTES = 32;
  const int KEY_BITS = 256;
  unsigned char key[32] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f
  };

#else
  #error "You must define one variant"
#endif

// IV (even though ECB-style use ignores it, AESLib wants it)
unsigned char iv[16] = {0};

AESLib aesLib;

void setup() {
    Serial.begin(115200);
    delay(1);

    Serial.println("Starting...");

    const char *input_message =
        "I am honored to be with you today at your commencement from one of the "
        "finest universities in the world. I never graduated from college. Truth "
        "be told, this is the closest I've ever gotten to a college graduation. "
        "Today I want to tell you three stories from my life. That's it. No big "
        "deal. Just three stories. The first story is about connecting the dots. "
        "I dropped out of Reed College after the first 6 months, but then stayed "
        "around as";

    size_t input_len = strlen(input_message);
    size_t padded_len = ((input_len + 15) / 16) * 16;

    unsigned char *plain = (unsigned char *)malloc(padded_len);
    unsigned char *cipher_text = (unsigned char *)malloc(padded_len);
    unsigned char *dec = (unsigned char *)malloc(padded_len);

    if (!plain || !cipher_text || !dec) {
        Serial.println("malloc failed");
        return;
    }

    memset(plain, 0, padded_len);
    memcpy(plain, input_message, input_len);

    // Benchmark
    unsigned long t0 = micros();
    for (int n = 0; n < NUM_ITERATIONS; ++n) {
        // Encrypt in 16-byte chunks
        for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
            aesLib.encrypt(
                plain + i,
                BLOCK_SIZE,
                cipher_text + i,
                key,
                KEY_BITS,
                iv
            );
        }

        // Decrypt in 16-byte chunks
        for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
            aesLib.decrypt(
                cipher_text + i,
                BLOCK_SIZE,
                dec + i,
                key,
                KEY_BITS,
                iv
            );
        }
    }
    unsigned long elapsed = micros() - t0;

    Serial.print("Elapsed (ms): ");
    Serial.println(elapsed / 1000.0, 3);

    free(plain);
    free(cipher_text);
    free(dec);
}

void loop() {}
