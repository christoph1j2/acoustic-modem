/* hamming-interleave.c */

#include "hamming-interleave.h"
#include "matrix.h"

#define K 4 /* message length / data bit count */
#define N 7 /* codeword length */
#define B 8 /* interleaving block length */
#define P 3 /* parity bit count */

/* Statically set Generator Matrix for simplicity */
const int G[K][N] = {
    {1, 1, 1, 0, 0, 0, 0},
    {1, 0, 0, 1, 1, 0, 0},
    {0, 1, 0, 1, 0, 1, 0},
    {1, 1, 0, 1, 0, 0, 1}};

/* Statically set Parity-check matrix for simplicity */
const int H[P][N] = {
    {1, 0, 1, 0, 1, 0, 1},
    {0, 1, 1, 0, 0, 1, 1},
    {0, 0, 0, 1, 1, 1, 1}};

/* ### TRANSMITTER FUNCTIONS ### */

/**
 * Create a codeword from a nibble
 */
unsigned char *hamming_encode(unsigned char *nibble)
{
    int row, col;
    int sum;
    unsigned char *codeword = NULL;

    /* Sanity check */
    if (!nibble)
        return NULL;

    /* Allocate memory for codeword */
    codeword = (unsigned char *)malloc(N);
    if (codeword == NULL)
    {
        fprintf(stderr, "Failed to allocate");
        return NULL;
    }

    printf("\nNibble: 0b");
    printf("%d%d%d%d", nibble[0], nibble[1], nibble[2], nibble[3]);

    /* Multiply the message u with generator G (u*G)*/
    for (col = 0; col < N; col++)
    {
        sum = 0;
        for (row = 0; row < K; row++)
        {
            sum ^= (nibble[row] & G[row][col]); /* Z_2 sum */
        }
        codeword[col] = sum;
    }

    printf("\nEncoded nibble: 0b");
    printf("%d%d%d%d%d%d%d", codeword[0], codeword[1], codeword[2], codeword[3], codeword[4], codeword[5], codeword[6]);

    return codeword;
}

/**
 * Helper method for calculating the encoded bits length after hamming from raw bits length
 */
int get_encoded_bits_length(int raw_bits_length)
{
    int nibble_count = raw_bits_length / 4;
    /* nibble count (4), but hamming made every nibble map 4->7, so we multiply nibble_count by 7 */
    return nibble_count * N;
}

/**
 * Interleave all 8-codeword blocks from encoded_bits matrix
 * => return every 56 bit block concatenated as column major instead of row major
 */
unsigned char *interleave_bits(matrix *encoded_bits, int nibble_count)
{
    int block, col, row, pos = 0, encoded_bits_length, block_count;
    unsigned char *interleaved_bits = NULL;

    encoded_bits_length = get_encoded_bits_length(nibble_count * 4);
    interleaved_bits = (unsigned char *)malloc(encoded_bits_length);
    if (!interleaved_bits)
    {
        fprintf(stderr, "Failed to allocate");
        return NULL;
    }

    block_count = nibble_count / B; /* every block contains 4B of data */
    for (block = 0; block < block_count; block++)
    {
        /* now transpose the matrix of encoded_bits by blocks of 8 and save to interleaved_bits */
        printf("Block %d:\n", block);
        for (col = 0; col < N; col++) /* every codeword is 7 bits */
        {
            for (row = 0; row < B; row++) /* block of 8 codewords */
            {
                interleaved_bits[pos] = encoded_bits->items[row + block * B][col];
                printf("%d", interleaved_bits[pos]);
                pos++;
            }
        }
        printf("\n");
    }
    printf("\n");

    return interleaved_bits;
}

/**
 * Encode raw_bits via hamming (7,4) & interleave
 */
unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length)
{
    int row, col, nibble_count;
    unsigned char *codeword = NULL;
    matrix *encoded_bits = NULL;
    unsigned char *interleaved_bits = NULL;

    /* Sanity check */
    if (!raw_bits)
        return NULL;

    /* Initialize encoded_bits matrix */
    encoded_bits = create_matrix(raw_bits_length / K, N); /* hamming maps 4 bits to 7 bits */
    if (!encoded_bits)
    {
        return NULL;
    }

    /* Send nibbles for hamming encode */
    nibble_count = raw_bits_length / K;
    for (row = 0; row < nibble_count; row++)
    {
        /* Save codeword to encoded_bits matrix */
        codeword = hamming_encode(&raw_bits[row * K]); /* send address of first bit in nibble */
        if (!codeword)
        {
            matrix_free(&encoded_bits);
            return NULL;
        }
        for (col = 0; col < N; col++)
            encoded_bits->items[row][col] = codeword[col];

        /* Free codeword memory */
        free(codeword);
    }
    printf("\n------------------------");
    printf("\n");

    /* Send codeblocks for interleaving */
    interleaved_bits = interleave_bits(encoded_bits, nibble_count);

    /* Cleanup and return */
    matrix_free(&encoded_bits);

    return interleaved_bits;
}

/* ### RECEIVER FUNCTIONS ### */
unsigned char *deinterleave_bits(matrix *extracted_bits, int *count)
{
    unsigned char *deinterleaved_bits = NULL;
    int row, col, pos = 0;

    /* Sanity check */
    if (!extracted_bits)
        return NULL;

    /* Allocate memory for deinterleaved bits */
    deinterleaved_bits = (unsigned char *)malloc(extracted_bits->rows * extracted_bits->cols);
    if (!deinterleaved_bits)
        return NULL;

    /* Deinterleave bits (matrix transpose) */
    for (row = 0; row < (int)extracted_bits->rows; row++)
    {
        for (col = 0; col < N; col++)
        {
            deinterleaved_bits[pos] = extracted_bits->items[row][col];
            pos++;
        }
        (*count)++;
    }

    /*(*count)++;*/
    return deinterleaved_bits;
}

unsigned char *hamming_decode(unsigned char *codeword)
{
    int row, col, sum, err;
    unsigned char *syndrome = NULL, *data;

    /* Sanity check */
    if (!codeword)
        return NULL;

    /* Allocate memory for syndrome */
    syndrome = (unsigned char *)malloc(P);
    if (!syndrome)
        return NULL;

    /* Calculate syndrome  */
    for (row = 0; row < P; row++)
    {
        sum = 0;
        for (col = 0; col < N; col++)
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
    data = (unsigned char *)malloc(K);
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

unsigned char *deconstruct_code(matrix *extracted_bits)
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
    decoded_bits = (unsigned char *)malloc(K * codeword_count);
    if (!decoded_bits)
    {
        free(deinterleaved_bits);
        deinterleaved_bits = NULL;
        return NULL;
    }

    /* Decode and fix via syndrome */
    for (i = 0; i < codeword_count * N; i += N)
    {
        decoded_message = hamming_decode(&deinterleaved_bits[i]);
        if (!decoded_message)
        {
            free(deinterleaved_bits);
            deinterleaved_bits = NULL;
            free(decoded_bits);
            decoded_bits = NULL;
            free(decoded_message);
            decoded_message = NULL;
            return NULL;
        }
        memcpy(&decoded_bits[pos], decoded_message, K);
        pos += K;
        free(decoded_message);
    }

    /* Cleanup and return */
    free(deinterleaved_bits);
    deinterleaved_bits = NULL;
    decoded_message = NULL;

    return decoded_bits;
}