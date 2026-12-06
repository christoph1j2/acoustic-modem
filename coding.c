/* coding.c */

#include "coding.h"

/**
 * Helper method to create matrices
 */
matrix *create_matrix(unsigned int rows, unsigned int cols)
{
    matrix *new;
    int i, j;

    /* Sanity check */
    if (!rows || !cols)
        return NULL;

    /* Memory alloc */
    new = (matrix *)malloc(sizeof(matrix));
    if (!new)
        return NULL;

    new->rows = rows;
    new->cols = cols;
    new->items = (int **)malloc(rows * sizeof(int *));
    if (!(new->items))
    {
        free(new);
        return NULL;
    }

    /* Setup Illife vectors */
    for (i = 0; i < (int)rows; i++)
    {
        new->items[i] = (int *)malloc(cols * sizeof(int));
        if (!(new->items[i]))
        {
            for (i--; i >= 0; i--)
                free(new->items[i]);
            free(new->items);
            free(new);
            return NULL;
        }
    }

    /* Initialize matrix with zeroes */
    for (i = 0; i < (int)rows; i++)
        for (j = 0; j < (int)cols; j++)
            new->items[i][j] = 0;

    /* return */
    return new;
}

/**
 * Encode raw_bits via hamming (7,4) & interleave
 */
unsigned char *construct_code(unsigned char *raw_bits, int raw_bits_length)
{
    int i, pos = 0;
    unsigned char *encoded_bits, *nibble;

    /* Sanity check */
    if (!raw_bits)
        return NULL;

    for (i = 0; i < raw_bits_length; i++)
    {
        printf("%d", raw_bits[i]);
    }
    printf("\n");
}