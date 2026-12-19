/* hamming-interleave.h */

#ifndef __CODING_H__
#define __CODING_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"

/* Transmitter */
unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length); /* Hamming & interleave */
int get_encoded_bits_length(int raw_bits_length); /* returns the final encoded bits length after hamming + interleaving */

/* Receiver */
unsigned char *deconstruct_code(matrix *extracted_bits); /* de-Hamming & de-interleave */

#endif