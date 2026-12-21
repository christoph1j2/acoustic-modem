/* wav-io.h */

#ifndef __WAV_IO_H__
#define __WAV_IO_H__

/**
 * @brief Write an array of mono samples (44 100 Hz) to WAV file. 
 * 
 * @param[in] path Output path.
 * @param[in] samples Samples to save to WAV file.
 * @param[in] sample_count Number of samples.
 * @return int Exit code.
 * @retval 0 Success.
 * @retval 2 Invalid output destination.
 */
int wav_write(const char *path, const short *samples, int sample_count);

/**
 * @brief Loads WAV and check params (mono, 44 100 Hz, 16bit PCM).
 * 
 * @param[in] path Input path.
 * @param[out] out_samples Pointer to where read samples should be saved to.
 * @param[out] out_count Number of read samples.
 * @return int Exit code.
 * @retval 0  Success.
 * @retval 1  Input file not found.
 * @retval 10 Unsupported WAV format.
 * @retval 11 Invalid WAV file.
 */
int wav_read(const char *path, short **out_samples, int *out_count);

#endif
