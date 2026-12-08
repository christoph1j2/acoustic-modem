/* dsp.c */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "dsp.h"

#define AMPLITUDE 16383
#define SAMPLE_RATE 44100
#define SAMPLES_PER_BIT 441
#define FREQ_0 2200
#define FREQ_1 1200
#define SILENT_SAMPLES 4410

short *sample_bits(unsigned char *bits, int frame_length)
{
    int i, total_samples;
    short tone_0[SAMPLES_PER_BIT], tone_1[SAMPLES_PER_BIT];
    short *samples;

    /* Calculate samples for 0 & 1 and save into LUTs */
    for (i = 0; i < SAMPLES_PER_BIT; i++)
    {
        tone_0[i] = AMPLITUDE * sin((2 * M_PI * FREQ_0 * i) / SAMPLE_RATE);
        tone_1[i] = AMPLITUDE * sin((2 * M_PI * FREQ_1 * i) / SAMPLE_RATE);
    }

    /*  */
    total_samples = SILENT_SAMPLES + (frame_length * 441) + SILENT_SAMPLES;
    samples = calloc(total_samples, sizeof(short));

    return 2;
}