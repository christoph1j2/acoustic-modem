/* encoder.h */

#ifndef __ENCODER_H__
#define __ENCODER_H__

/**
 * @brief Encodes input file into output WAV file
 * 
 * @param[in] in_path Path to the input file. 
 * @param[in] out_path Path to the output WAV file.
 * @retval 0  Success.
 * @retval 1  Input file not found or memory allocation failed.
 * @retval 2  Invalid output destination.
 * @retval 4  Invalid input size. 
 */
int encode_file(const char *in_path, const char *out_path);

#endif
