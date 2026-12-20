/* dsp.h */

#ifndef __DSP_H__
#define __DSP_H__

short *sample_bits(const unsigned char *bits, int frame_length, int *sample_count);

int decode_bit_at(const short *window_start);
double bit_energy_diff(const short *window_start);

#endif
