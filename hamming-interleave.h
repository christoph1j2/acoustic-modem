/* hamming-interleave.h */

#ifndef __CODING_H__
#define __CODING_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"

/* Transmitter */
unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length); /* Hamming & interleave */

unsigned char *hamming_encode(unsigned char *nibble); /* Hamming encode */

unsigned char *interleave_bits(matrix *encoded_bits, int nibble_count); /* Interleave 8-codeword block */

int get_encoded_bits_length(int raw_bits_length); /* returns the final encoded bits length after hamming + interleaving */

/* Receiver */
unsigned char *deconstruct_code(matrix *extracted_bits);
unsigned char *deinterleave_bits(matrix *extracted_bits, int *count);
unsigned char *hamming_decode(unsigned char *codeword);

#endif