/* matrix.c */

#include <stdlib.h>
#include "../headers/matrix.h"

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
    matrix *mat = NULL;
    int i, j;

    /* Sanity check */
    if (!rows || !cols)
        return NULL;

    /* Memory alloc */
    mat = (matrix *)malloc(sizeof(matrix));
    if (!mat)
        return NULL;

    mat->rows = rows;
    mat->cols = cols;
    mat->items = (int **)malloc(rows * sizeof(int *));
    if (!(mat->items))
    {
        free(mat);
        return NULL;
    }

    /* Setup Illife vectors */
    for (i = 0; i < (int)rows; i++)
    {
        mat->items[i] = (int *)malloc(cols * sizeof(int));
        if (!(mat->items[i]))
        {
            for (i--; i >= 0; i--)
                free(mat->items[i]);
            free(mat->items);
            free(mat);
            return NULL;
        }
    }

    /* Initialize matrix with zeroes */
    for (i = 0; i < (int)rows; i++)
        for (j = 0; j < (int)cols; j++)
            mat->items[i][j] = 0;

    /* Return matrix pointer */
    return mat;
}
