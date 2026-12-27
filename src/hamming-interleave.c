/* hamming-interleave.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/hamming-interleave.h"
#include "../headers/matrix.h"
#include "../headers/constants.h"

#define PARITY_BIT_COUNT 3 /* parity bit count */

/* Statically set Generator Matrix for simplicity */
static const int G[MESSAGE_LENGTH][CODEWORD_LENGTH] = {
    {1, 1, 1, 0, 0, 0, 0},
    {1, 0, 0, 1, 1, 0, 0},
    {0, 1, 0, 1, 0, 1, 0},
    {1, 1, 0, 1, 0, 0, 1}};

/* Statically set Parity-check matrix for simplicity */
static const int H[PARITY_BIT_COUNT][CODEWORD_LENGTH] = {
    {1, 0, 1, 0, 1, 0, 1},
    {0, 1, 1, 0, 0, 1, 1},
    {0, 0, 0, 1, 1, 1, 1}};


/**
 * @brief Create a codeword from a nibble
 * 
 * @param[in] nibble Pointer to a nibble (4 bits / halfbyte).
 * @return unsigned char* Pointer to codeword (7 bits).
 */
static unsigned char *hamming_encode(const unsigned char *nibble)
{
    int row, col;
    int sum;
    unsigned char *codeword = NULL;

    /* Sanity check */
    if (!nibble)
        return NULL;

    /* Allocate memory for codeword */
    codeword = (unsigned char *)malloc(CODEWORD_LENGTH);
    if (codeword == NULL)
    {
        fprintf(stderr, "Failed to allocate.\n");
        return NULL;
    }

    /* Multiply the message u with generator G (u*G)*/
    for (col = 0; col < CODEWORD_LENGTH; col++)
    {
        sum = 0;
        for (row = 0; row < MESSAGE_LENGTH; row++)
        {
            sum ^= (nibble[row] & G[row][col]); /* Z_2 sum */
        }
        codeword[col] = sum;
    }

    return codeword;
}

/**
 * @brief Interleaves all 8-codeword blocks from encoded_bits matrix
 * 
 * @param[in] encoded_bits Matrix pointer to 'nibble-count' rows of Hamming-encoded codewords.
 * @param[in] nibble_count Number of rows of encoded_bits matrix.
 * @return unsigned char* Pointer to interleaved bits.
 */
static unsigned char *interleave_bits(const matrix *encoded_bits, int nibble_count)
{
    int block, col, row, pos = 0, encoded_bits_length, block_count;
    unsigned char *interleaved_bits = NULL;

    encoded_bits_length = get_encoded_bits_length(nibble_count * MESSAGE_LENGTH);
    interleaved_bits = (unsigned char *)malloc(encoded_bits_length);
    if (!interleaved_bits)
    {
        fprintf(stderr, "Failed to allocate.\n");
        return NULL;
    }

    block_count = nibble_count / BLOCK_LENGTH; /* every block contains 4B of data */
    for (block = 0; block < block_count; block++)
    {
        /* now transpose the matrix of encoded_bits by blocks of 8 and save to interleaved_bits */
        for (col = 0; col < CODEWORD_LENGTH; col++) /* every codeword is 7 bits */
        {
            for (row = 0; row < BLOCK_LENGTH; row++) /* block of 8 codewords */
            {
                interleaved_bits[pos] = encoded_bits->items[row + block * BLOCK_LENGTH][col];
                pos++;
            }
        }
    }

    return interleaved_bits;
}

int get_encoded_bits_length(int raw_bits_length)
{
    int nibble_count = raw_bits_length / MESSAGE_LENGTH;
    /* nibble count (4), but hamming made every nibble map 4->7, so we multiply nibble_count by 7 */
    return nibble_count * CODEWORD_LENGTH;
}

unsigned char *construct_code(const unsigned char *raw_bits, int raw_bits_length)
{
    int row, col, nibble_count;
    unsigned char *codeword = NULL;
    matrix *encoded_bits = NULL;
    unsigned char *interleaved_bits = NULL;

    /* Sanity check */
    if (!raw_bits || raw_bits_length <= 0)
        return NULL;

    /* Initialize encoded_bits matrix */
    encoded_bits = create_matrix(raw_bits_length / MESSAGE_LENGTH, CODEWORD_LENGTH); /* hamming maps 4 bits to 7 bits */
    if (!encoded_bits)
    {
        return NULL;
    }

    /* Send nibbles for hamming encode */
    nibble_count = raw_bits_length / MESSAGE_LENGTH;
    for (row = 0; row < nibble_count; row++)
    {
        /* Save codeword to encoded_bits matrix */
        codeword = hamming_encode(&raw_bits[row * MESSAGE_LENGTH]); /* send address of first bit in nibble */
        if (!codeword)
        {
            matrix_free(&encoded_bits);
            return NULL;
        }
        for (col = 0; col < CODEWORD_LENGTH; col++)
            encoded_bits->items[row][col] = codeword[col];

        /* Free codeword memory */
        free(codeword);
    }

    /* Send codeblocks for interleaving */
    interleaved_bits = interleave_bits(encoded_bits, nibble_count);

    /* Cleanup and return */
    matrix_free(&encoded_bits);

    return interleaved_bits;
}



/**
 * @brief De-interleaves bits.
 * 
 * @param[in] extracted_bits Pointer to matrix of interleaved bits.
 * @param[out] count Number of codewords
 * @return unsigned char* Pointer to deinterleaved bits.
 */
static unsigned char *deinterleave_bits(const matrix *extracted_bits, int *count)
{
    unsigned char *deinterleaved_bits = NULL;
    int row, col, pos = 0;

    /* Sanity check */
    if (!extracted_bits || !count)
        return NULL;

    *count = 0;

    /* Allocate memory for deinterleaved bits */
    deinterleaved_bits = (unsigned char *)malloc(extracted_bits->rows * extracted_bits->cols);
    if (!deinterleaved_bits)
        return NULL;

    /* Deinterleave bits (matrix transpose) */
    for (row = 0; row < (int)extracted_bits->rows; row++)
    {
        for (col = 0; col < CODEWORD_LENGTH; col++)
        {
            deinterleaved_bits[pos] = extracted_bits->items[row][col];
            pos++;
        }
        (*count)++;
    }

    return deinterleaved_bits;
}

/**
 * @brief Decodes a codeword by multiplying codeword with parity-check matrix and then fixing the bit on position 'syndrome'
 * 
 * @param[in,out] codeword Pointer to the start of a 7 bit codeword.
 * @return unsigned char* Pointer to decoded 4 bit word.
 */
static unsigned char *hamming_decode(unsigned char *codeword)
{
    int row, col, sum, err;
    unsigned char *syndrome = NULL, *data = NULL;

    /* Sanity check */
    if (!codeword)
        return NULL;

    /* Allocate memory for syndrome */
    syndrome = (unsigned char *)malloc(PARITY_BIT_COUNT);
    if (!syndrome)
        return NULL;

    /* Calculate syndrome  */
    for (row = 0; row < PARITY_BIT_COUNT; row++)
    {
        sum = 0;
        for (col = 0; col < CODEWORD_LENGTH; col++)
        {
            sum ^= (H[row][col] & codeword[col]);
        }
        syndrome[row] = sum;
    }

    /* Flip bit at position indicated by syndrome */
    err = syndrome[0] + (syndrome[1] << 1) + (syndrome[2] << 2);
    if (err > 0)
        codeword[err - 1] ^= 1;

    /* Allocate memory for data */
    data = (unsigned char *)malloc(MESSAGE_LENGTH);
    if (!data)
    {
        free(syndrome);
        return NULL;
    }

    /* Extract data from codeword */
    data[0] = codeword[2];
    data[1] = codeword[4];
    data[2] = codeword[5];
    data[3] = codeword[6];

    /* Cleanup and return */
    free(syndrome);
    syndrome = NULL;

    return data;
}

unsigned char *deconstruct_code(const matrix *extracted_bits)
{
    unsigned char *deinterleaved_bits = NULL, *decoded_bits = NULL, *decoded_message = NULL;
    int pos = 0, i, codeword_count = 0;

    /* Sanity check */
    if (!extracted_bits)
        return NULL;

    /* Deinterleave matrix */
    deinterleaved_bits = deinterleave_bits(extracted_bits, &codeword_count);
    if (!deinterleaved_bits)
    {
        return NULL;
    }

    /* Allocate memory for decoded bits */
    decoded_bits = (unsigned char *)malloc(MESSAGE_LENGTH * codeword_count);
    if (!decoded_bits)
    {
        free(deinterleaved_bits);
        deinterleaved_bits = NULL;
        return NULL;
    }

    /* Decode and fix via syndrome */
    for (i = 0; i < codeword_count * CODEWORD_LENGTH; i += CODEWORD_LENGTH)
    {
        decoded_message = hamming_decode(&deinterleaved_bits[i]);
        if (!decoded_message)
        {
            free(deinterleaved_bits);
            deinterleaved_bits = NULL;
            free(decoded_bits);
            decoded_bits = NULL;
            return NULL;
        }
        memcpy(&decoded_bits[pos], decoded_message, MESSAGE_LENGTH);
        pos += MESSAGE_LENGTH;
        free(decoded_message);
    }

    /* Cleanup and return */
    free(deinterleaved_bits);
    deinterleaved_bits = NULL;
    decoded_message = NULL;

    return decoded_bits;
}
