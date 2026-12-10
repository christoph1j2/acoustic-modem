/* encoder.h */

#ifndef __ENCODER_H__
#define __ENCODER_H__

#include <stdio.h>
#include <stdlib.h>

int encode_file(char *in_path, char *out_path);
int get_raw_bits_length(int length);
unsigned char *extract_bits(unsigned char *data, int length);
unsigned char *create_frame(unsigned char *encoded_bits, int data_length);

#endif