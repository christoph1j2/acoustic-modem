/* dsp.h */

#ifndef __DSP_H__
#define __DSP_H__

short *sample_bits(unsigned char *bits, int frame_length, int *sample_count);

int decode_bit_at(const short *window_start, double coeff_zero, double coeff_one);
double goertzel_coeff(double target_freq);

#endif