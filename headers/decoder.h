/* decoder.h */

#ifndef __DECODER_H__
#define __DECODER_H__

/**
 * @brief Decodes input WAV file into output file
 * 
 * @param[in] in_path Path to the input WAV file.
 * @param[in] out_path Path to the output file.
 * @retval 0  Success.
 * @retval 1  Input file not found or memory allocation failed.
 * @retval 2  Invalid output destination.
 * @retval 10 Unsupported WAV format.
 * @retval 11 Invalid WAV file.
 * @retval 20 No signal detected.
 * @retval 21 Corrupted data.
 */
int decode_file(const char *in_path, const char *out_path);

#endif
