/* cipher_constants.c  */
#include "cipher_constants.h"

/* global parameter tables – one single definition, visible to all .c files */
const uint8_t  block_sizes[] = {32, 48, 48, 64, 64, 96, 96, 128, 128, 128};
const uint16_t key_sizes[]   = {64, 72, 96, 96, 128, 96, 144, 128, 192, 256};
