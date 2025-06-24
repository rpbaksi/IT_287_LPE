#include <AESLib.h>
#include <string.h> // For memcpy

// Define the AES key (16 bytes for AES-128)
unsigned char key[16] = {'6', '5', '8', '1', 'v', '2', '3', '4', '7', '9', 'h', '7', '4', 'f', 'r', 'x'};

// Define the initialization vector (IV) - 16 bytes
unsigned char iv[16] = {'1', '2', '3', '4', '5', '6', '7', '8', '9', '0', 'a', 'b', 'c', 'd', 'e', 'f'};

// AES object
AESLib aesLib;

// Function to print data in hex format
void print_hex(const char *label, unsigned char *data, size_t len) {
    Serial.print(label);
    for (size_t i = 0; i < len; i++) {
        Serial.printf("%02x", data[i]);
    }
    Serial.println();
}

void setup() {
    // Initialize serial communication for debugging
    Serial.begin(115200);
    delay(1); // Wait for serial monitor to initialize

    // Original input message
    const char *input_message = "I am honored to be with you today at your commencement from one of the finest universities in the world. I never graduated from college. Truth be told, this is the closest I've ever gotten to a college graduation. Today I want to tell you three stories from my life. That's it. No big deal. Just three stories. The first story is about connecting the dots. I dropped out of Reed College after the first 6 months, but then stayed around as"; 
    
    size_t input_len = strlen(input_message); // Calculate the length of the input message

    // Allocate memory for the input, padded to the nearest 16-byte block
    size_t padded_len = (input_len + 15) / 16 * 16; // Ensure the length is a multiple of 16
    unsigned char* input = (unsigned char*)malloc(padded_len);
    memset(input, 0, padded_len); // Clear allocated memory
    memcpy(input, input_message, input_len); // Copy the input message into the buffer

    // Allocate buffers for encrypted and decrypted data
    unsigned char* encrypted = (unsigned char*)malloc(padded_len);
    unsigned char* decrypted = (unsigned char*)malloc(padded_len);

    // Start timer
    unsigned long start_time = millis();

    // Perform encryption and decryption in a loop
    for (int iter = 0; iter < 10000; iter++) {
        // Encrypt the message block by block
        for (size_t i = 0; i < padded_len; i += 16) {
            aesLib.encrypt(input + i, 16, encrypted + i, key, 128, iv);
        }

        // Decrypt the message block by block
        for (size_t i = 0; i < padded_len; i += 16) {
            aesLib.decrypt(encrypted + i, 16, decrypted + i, key, 128, iv);
        }
    }

    // End timer
    unsigned long end_time = millis();

    // Optionally print decrypted output
    for (size_t i = 0; i < padded_len; i++) {
        //Serial.print((char)decrypted[i]);
    }
    Serial.println();

    // Print total time for all iterations
    unsigned long total_time = end_time - start_time;
    Serial.print("Total Time(ms): ");
    Serial.println(total_time);

    // Free allocated memory
    free(input);
    free(encrypted);
    free(decrypted);
}

void loop() {
    // Empty loop as all processing is done in setup
} 