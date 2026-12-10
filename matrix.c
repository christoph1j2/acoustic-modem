/* matrix.c */

#include "matrix.h"

void matrix_free(matrix **pm)
{
    int i;

    /* sanity check */
    if (!pm || !*pm) return;

    /* free the memory */
    for (i = 0; i < (int) (*pm)->rows; i++) free((*pm)->items[i]);
    free((*pm)->items);
    free(*pm);
    *pm = NULL;
}

matrix *create_matrix(unsigned int rows, unsigned int cols)
{
    matrix *new = NULL;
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