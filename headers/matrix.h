/* matrix.h */

#ifndef __MATRIX_H__
#define __MATRIX_H__

/**
 * @brief Matrix structure (Iliffe vector)
 */
typedef struct
{
    unsigned int rows, cols;
    int **items;
} matrix;

/**
 * @brief Allocates a 2D integer matrix filled with zeroes.
 * 
 * @param[in] rows Number of rows (>0)
 * @param[in] cols Number of cols (>0)
 * @return matrix* Pointer to the new matrix or NULL on failure.
 */
matrix *create_matrix(unsigned int rows, unsigned int cols);

/**
 * @brief Frees a matrix and sets pointer to NULL.
 * 
 * @param[in,out] pm Address of the matrix pointer to free
 */
void matrix_free(matrix **pm);

#endif
