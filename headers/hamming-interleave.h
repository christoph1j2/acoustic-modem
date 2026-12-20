/* hamming-interleave.h */

#ifndef __HAMMING_INTERLEAVE_H__
#define __HAMMING_INTERLEAVE_H__

#include "matrix.h"

/* Transmitter */
unsigned char *construct_code(const unsigned char *raw_bits, int raw_bits_length); /* Hamming & interleave */
int get_encoded_bits_length(int raw_bits_length); /* returns the final encoded bits length after hamming + interleaving */

/* Receiver */
unsigned char *deconstruct_code(const matrix *extracted_bits); /* de-Hamming & de-interleave */

#endif
