/* coding.h */

#ifndef __CODING_H__
#define __CODING_H__

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    unsigned int rows, cols;
    int **items;
} matrix;

matrix *create_matrix(unsigned int rows, unsigned int cols); /* Generator & Parity-check matrices*/

unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length); /* Hamming & interleave */

unsigned char *hamming_encode(unsigned char *nibble); /* Hamming encode */

unsigned char *interleave_block(unsigned char *code_block); /* Interleave 8-codeword block */

#endif