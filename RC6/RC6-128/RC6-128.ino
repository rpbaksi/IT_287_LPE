#include <Arduino.h> 

#include <string.h>  // For memcpy and memset 

 

#define BLOCK_SIZE 16       // RC6 operates on 128-bit blocks (16 bytes) 

#define ROUNDS 20           // Default number of rounds for RC6 

#define KEY_SIZE 24         // 192-bit key (24 bytes) 

#define NUM_LOOPS 10000000    // Number of iterations for encryption/decryption loops 

 

// Define a struct for RC6's state 

struct RC6State { 

    uint32_t S[2 * ROUNDS + 4];  // Subkey array 

}; 

 

// Define a left rotation function 

uint32_t rotate_left(uint32_t value, uint8_t shift) { 

    return (value << shift) | (value >> (32 - shift)); 

} 

 

// Define a right rotation function (needed for decryption) 

uint32_t rotate_right(uint32_t value, uint8_t shift) { 

    return (value >> shift) | (value << (32 - shift)); 

} 

 

// RC6 key expansion function 

void rc6_key_expansion(const uint8_t *key, RC6State *state) { 

    uint32_t P = 0xB7E15163; 

    uint32_t Q = 0x9E3779B9; 

    uint32_t L[KEY_SIZE / 4];  // Convert the key to an array of uint32_t (now 24/4 = 6 elements) 

     

    for (int i = 0; i < KEY_SIZE / 4; i++) { 

        L[i] = (key[i * 4] << 24) | (key[i * 4 + 1] << 16) | (key[i * 4 + 2] << 8) | key[i * 4 + 3]; 

    } 

     

    state->S[0] = P; 

    for (int i = 1; i < 2 * ROUNDS + 4; i++) { 

        state->S[i] = state->S[i - 1] + Q; 

    } 

 

    uint32_t A = 0, B = 0; 

    int i = 0, j = 0; 

    int k = 3 * max(KEY_SIZE / 4, 2 * ROUNDS + 4); 

 

    for (int z = 0; z < k; z++) { 

        A = state->S[i] = rotate_left(state->S[i] + A + B, 3); 

        B = L[j] = rotate_left(L[j] + A + B, (A + B) & 31); 

        i = (i + 1) % (2 * ROUNDS + 4); 

        j = (j + 1) % (KEY_SIZE / 4); 

    } 

} 

 

// RC6 encryption function (for one block) 

void rc6_encrypt(RC6State *state, uint8_t *block, uint8_t *output) { 

    uint32_t A, B, C, D, t, u; 

    A = (block[0] << 24) | (block[1] << 16) | (block[2] << 8) | block[3]; 

    B = (block[4] << 24) | (block[5] << 16) | (block[6] << 8) | block[7]; 

    C = (block[8] << 24) | (block[9] << 16) | (block[10] << 8) | block[11]; 

    D = (block[12] << 24) | (block[13] << 16) | (block[14] << 8) | block[15]; 

 

    B += state->S[0]; 

    D += state->S[1]; 

 

    for (int i = 1; i <= ROUNDS; i++) { 

        t = rotate_left(B * (2 * B + 1), 5); 

        u = rotate_left(D * (2 * D + 1), 5); 

        A = rotate_left(A ^ t, u) + state->S[2 * i]; 

        C = rotate_left(C ^ u, t) + state->S[2 * i + 1]; 

 

        // Swap A->B->C->D cyclically 

        uint32_t temp = A; 

        A = B; 

        B = C; 

        C = D; 

        D = temp; 

    } 

 

    A += state->S[2 * ROUNDS + 2]; 

    C += state->S[2 * ROUNDS + 3]; 

 

    // Store the result 

    output[0]  = (A >> 24) & 0xFF; 

    output[1]  = (A >> 16) & 0xFF; 

    output[2]  = (A >> 8) & 0xFF; 

    output[3]  = A & 0xFF; 

 

    output[4]  = (B >> 24) & 0xFF; 

    output[5]  = (B >> 16) & 0xFF; 

    output[6]  = (B >> 8) & 0xFF; 

    output[7]  = B & 0xFF; 

 

    output[8]  = (C >> 24) & 0xFF; 

    output[9]  = (C >> 16) & 0xFF; 

    output[10] = (C >> 8) & 0xFF; 

    output[11] = C & 0xFF; 

 

    output[12] = (D >> 24) & 0xFF; 

    output[13] = (D >> 16) & 0xFF; 

    output[14] = (D >> 8) & 0xFF; 

    output[15] = D & 0xFF; 

} 

 

// RC6 decryption function (for one block) 

// Note: Here we use right rotations to reverse the encryption's left rotations. 

void rc6_decrypt(RC6State *state, uint8_t *block, uint8_t *output) { 

    uint32_t A, B, C, D, t, u; 

    A = (block[0] << 24) | (block[1] << 16) | (block[2] << 8) | block[3]; 

    B = (block[4] << 24) | (block[5] << 16) | (block[6] << 8) | block[7]; 

    C = (block[8] << 24) | (block[9] << 16) | (block[10] << 8) | block[11]; 

    D = (block[12] << 24) | (block[13] << 16) | (block[14] << 8) | block[15]; 

 

    C -= state->S[2 * ROUNDS + 3]; 

    A -= state->S[2 * ROUNDS + 2]; 

 

    for (int i = ROUNDS; i >= 1; i--) { 

        // Reverse the cyclic swap: 

        // (A, B, C, D) becomes (D, A, B, C) 

        uint32_t temp = A; 

        A = D; 

        D = C; 

        C = B; 

        B = temp; 

 

        u = rotate_left(D * (2 * D + 1), 5); 

        t = rotate_left(B * (2 * B + 1), 5); 

        // Use right rotations here instead of left rotations. 

        C = rotate_right(C - state->S[2 * i + 1], t) ^ u; 

        A = rotate_right(A - state->S[2 * i], u) ^ t; 

    } 

 

    D -= state->S[1]; 

    B -= state->S[0]; 

 

    // Store the result 

    output[0]  = (A >> 24) & 0xFF; 

    output[1]  = (A >> 16) & 0xFF; 

    output[2]  = (A >> 8) & 0xFF; 

    output[3]  = A & 0xFF; 

 

    output[4]  = (B >> 24) & 0xFF; 

    output[5]  = (B >> 16) & 0xFF; 

    output[6]  = (B >> 8) & 0xFF; 

    output[7]  = B & 0xFF; 

 

    output[8]  = (C >> 24) & 0xFF; 

    output[9]  = (C >> 16) & 0xFF; 

    output[10] = (C >> 8) & 0xFF; 

    output[11] = C & 0xFF; 

 

    output[12] = (D >> 24) & 0xFF; 

    output[13] = (D >> 16) & 0xFF; 

    output[14] = (D >> 8) & 0xFF; 

    output[15] = D & 0xFF; 

} 

 

void setup() { 

    Serial.begin(115200); 

    delay(2000); // Wait for serial to initialize 

    Serial.println("Starting RC6-192 Test"); 

 

    // Define the input message as a C-string 

    const char *input_message =  

        "I am honored to be with you today at your commencement from one of the " 

        "finest universities in the world. I never graduated from college. Truth " 

        "be told, this is the closest I've ever gotten to a college graduation. " 

        "Today I want to tell you three stories from my life. That's it. No big " 

        "deal. Just three stories. The first story is about connecting the dots. " 

        "I dropped out of Reed College after the first 6 months, but then stayed " 

        "around as"; 

 

    size_t input_len = strlen(input_message); 

     

    // Calculate padded length (multiple of 16) 

    size_t padded_len = ((input_len + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE; 

     

    // Allocate buffers for the input (padded), encrypted, and decrypted data 

    uint8_t *input     = (uint8_t *) malloc(padded_len); 

    uint8_t *encrypted = (uint8_t *) malloc(padded_len); 

    uint8_t *decrypted = (uint8_t *) malloc(padded_len); 

     

    // Clear the input buffer and copy the message (padding with zeros) 

    memset(input, 0, padded_len); 

    memcpy(input, input_message, input_len); 

     

    // Expand the key using a 192-bit key (24 bytes) 

    uint8_t key[KEY_SIZE] = { 

        0x2b, 0x7e, 0x15, 0x16, 

        0x28, 0xae, 0xd2, 0xa6, 

        0xab, 0xf7, 0x97, 0x75, 

        0xa4, 0x43, 0xa6, 0x2f, 

        0x00, 0x11, 0x22, 0x33, 

        0x44, 0x55, 0x66, 0x77 

    }; 

    RC6State state; 

    rc6_key_expansion(key, &state); 

     

    // Encrypt and then decrypt each 16-byte block of the padded message 

    for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) { 

        rc6_encrypt(&state, input + i, encrypted + i); 

        rc6_decrypt(&state, encrypted + i, decrypted + i); 

    } 

     

    // **Important**: Null-terminate the decrypted text at the original length 

    // so we can print it properly as a C-string. 

    decrypted[input_len] = '\0'; 

 

    // Print the decrypted message to verify it matches the original 

    Serial.print("Decrypted Message: "); 

    Serial.println((char*)decrypted); 

 

    // Benchmark: Run encryption/decryption on the entire message for NUM_LOOPS iterations 

    unsigned long startTime = micros(); 

    for (int loop = 0; loop < NUM_LOOPS; loop++) { 

        for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) { 

            rc6_encrypt(&state, input + i, encrypted + i); 

            rc6_decrypt(&state, encrypted + i, decrypted + i); 

        } 

    } 

    unsigned long totalTime = micros() - startTime; 

    Serial.print("Total Time (ms) for "); 

    Serial.print(NUM_LOOPS); 

    Serial.print(" iterations: "); 

    Serial.println(totalTime / 1000.0, 6); 

     

    // Free allocated memory 

    free(input); 

    free(encrypted); 

    free(decrypted); 

} 

 

void loop() { 

    // Nothing to do here 

} 

 

 