/* hamming-interleave.h */

#ifndef __HAMMING_INTERLEAVE_H__
#define __HAMMING_INTERLEAVE_H__

#include "matrix.h"

/**
 * @brief Encodes raw_bits via Hamming (7,4) and interleaves 8 codeword
 * blocks.
 * 
 * @param[in] raw_bits Pointer to bits to be encoded and interleaved.
 * @param[in] raw_bits_length Number of bits.
 * @return unsigned char* Pointer to encoded and interleaved bits able to be sampled.
 */
unsigned char *construct_code(const unsigned char *raw_bits, int raw_bits_length);

/**
 * @brief Calculates the encoded bits length after hamming from raw bits length.
 * 
 * @param raw_bits_length Initial number of bits.
 * @return int Number of bits after Hamming
 */
int get_encoded_bits_length(int raw_bits_length);


/**
 * @brief De-interleaves extracted_bits and decodes them.
 * 
 * @param[in] extracted_bits Matrix (Iliffe vectors) of encoded and interleaved bits.
 * @return unsigned char* Deinterleaved and decoded bits able to be saved to output file.
 */
unsigned char *deconstruct_code(const matrix *extracted_bits);

#endif
