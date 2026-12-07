/* coding.c */

#include "coding.h"
#include "matrix.h"

#define K 4 /* message length */
#define N 7 /* codeword length */

/**
 * Create a codeword from a nibble
 */
unsigned char *hamming_encode(unsigned char *nibble)
{
    int row, col;
    int sum;
    unsigned char* codeword;

    /* Statically set Generator Matrix for simplicity */
    int G[K][N] = {
        {1, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 1, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0},
        {1, 1, 0, 1, 0, 0, 1}
    };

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
 * Encode raw_bits via hamming (7,4) & interleave
 */
unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length)
{
    int i, j, pos = 0;
    unsigned char *codeword;
    matrix *encoded_bits;

    /* Sanity check */
    if (!raw_bits)
        return NULL;

    /* Initialize encoded_bits matrix */
    encoded_bits = create_matrix(raw_bits_length / 4, N); /* hamming maps 4 bits to 7 bits */

    /* Send nibbles for hamming encode */
    for (i = 0; i < raw_bits_length / 4; i ++)
    {
        /* Save codeword to encoded_bits matrix */
        codeword = hamming_encode(&raw_bits[i*4]);
        for (j = 0; j < 7; j++)
            encoded_bits->items[i][j] = codeword[j];

        /* Free codeword memory */
        free(codeword);

    }
    printf("\n------------------------");
    printf("\n");

    /* Cleanup and return */
    matrix_free(&encoded_bits);

    return NULL;
}