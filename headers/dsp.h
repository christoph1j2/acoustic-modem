/* dsp.h */

#ifndef __DSP_H__
#define __DSP_H__

/**
 * @brief Precalculates LUTs for 0 tone and 1 tone and then samples each encoded and interleaved bit and saves the values from LUT for the specific bit.
 * 
 * @param[in] bits Pointer to encoded and interleaved bits.
 * @param[in] frame_length Number of bits in frame.
 * @param[out] sample_count Total number of samples after frame sampling.
 * @return short* Pointer to samples to be saved to WAV.
 */
short *sample_bits(const unsigned char *bits, int frame_length, int *sample_count);

/**
 * @brief Determines whether the samples in the sample window line up with the 0 tone or 1 tone using Goertzel's algorithm.
 * 
 * @param[in] window_start Pointer to the start of the bit sample window (441).
 * @return int Decoded bit (0 or 1), or -1 on silence.
 */
int decode_bit_at(const short *window_start);

/**
 * @brief Calculates the difference in energies of 1 and 0 using Goertzel's algorithm.
 * 
 * @param[in] window_start Pointer to the start of the bit sample window (441).
 * @return double Bit energy difference.
 */
double bit_energy_diff(const short *window_start);

#endif
