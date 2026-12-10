/* matrix.h */

#ifndef __MATRIX_H__
#define __MATRIX_H__

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    unsigned int rows, cols;
    int **items;
} matrix;

matrix *create_matrix(unsigned int rows, unsigned int cols); /* Generator & Parity-check matrices*/
void matrix_free(matrix **pm);

#endif