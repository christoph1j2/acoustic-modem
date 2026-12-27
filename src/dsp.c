/* dsp.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../headers/dsp.h"
#include "../headers/constants.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define AMPLITUDE 16383
#define FREQ_0 2200
#define FREQ_1 1200
#define SILENT_SAMPLES 4410

static double coeff_zero = 0.0;
static double coeff_one = 0.0;
static int coeffs_ready = 0;

short *sample_bits(const unsigned char *bits, int frame_length, int *sample_count)
{
    int i, pos = SILENT_SAMPLES, total_samples;
    short tone_0[SAMPLES_PER_BIT], tone_1[SAMPLES_PER_BIT];
    short *samples = NULL, *tone = NULL;

    *sample_count = 2 * SILENT_SAMPLES; /* initialize sample_count at two times the SILENT_SAMPLE length */

    /* Calculate samples for 0 & 1 and save into LUTs */
    for (i = 0; i < SAMPLES_PER_BIT; i++)
    {
        tone_0[i] = AMPLITUDE * sin((2 * M_PI * FREQ_0 * i) / SAMPLE_RATE);
        tone_1[i] = AMPLITUDE * sin((2 * M_PI * FREQ_1 * i) / SAMPLE_RATE);
    }

    /* Allocate memory filled with 0 needed for samples from data frame (so we don't have to fill out the SILENT_SAMPLES) */
    total_samples = SILENT_SAMPLES + (frame_length * SAMPLES_PER_BIT) + SILENT_SAMPLES;
    samples = calloc(total_samples, sizeof(short));
    if (!samples)
    {
        fprintf(stderr, "Failed to allocate.\n");
        return NULL;
    }

    /* Copy samples for 0 or 1 for every bit from data frame */
    for (i = 0; i < frame_length; i++)
    {
        /* Determine whether bit at pos i is 1 or 0 */
        tone = (bits[i] == 0) ? tone_0 : tone_1;

        /* Copy the samples from specific LUT to samples at pos */
        memcpy(&samples[pos], tone, SAMPLES_PER_BIT * sizeof(short));
        pos += SAMPLES_PER_BIT;
        *sample_count += SAMPLES_PER_BIT;
    }

    return samples;
}

/**
 * @brief Calculates the Goertzel coefficient for a specific target frequency.
 * 
 * @param[in] target_freq The target frequency.
 * @return double Goertzel coefficient.
 */
static double goertzel_coeff(double target_freq)
{
    double omega = (2.0 * M_PI * target_freq) / SAMPLE_RATE;

    return 2.0 * cos(omega);
}

/**
 * @brief Initializes Goertzel coefficients for the two target frequencies so that it doesn't get recalculated on every call.
 */
static void init_coeffs(void)
{
    if (!coeffs_ready)
    {
        coeff_zero = goertzel_coeff(FREQ_0);
        coeff_one  = goertzel_coeff(FREQ_1);
        coeffs_ready = 1;
    }
}

/**
 * @brief Computes the squared magnitude (=energy) of a single target frequency using the Goertzel algorithm.
 * 
 * @param[in] samples Input sample window.
 * @param[in] sample_count Number of samples in the window (441).
 * @param[in] coeff Precomputed Goertzel coefficient (2 * cos(omega)).
 * @return double Squared DFT magnitude (signal energy) at the target frequency.
 */
static double goertzel_energy(const short *samples, int sample_count, double coeff)
{
    double s_0 = 0.0;
    double s_1 = 0.0;
    double s_2 = 0.0;
    int i;

    for (i = 0; i < sample_count; i++)
    {
        s_0 = (double)samples[i] + coeff * s_1 - s_2;
        s_2 = s_1;
        s_1 = s_0;
    }

    return (s_1 * s_1) + (s_2 * s_2) - (coeff * s_1 * s_2);
}

int decode_bit_at(const short *window_start)
{
    double e_zero, e_one;
    init_coeffs();

    /* Calculate energy of either bit */
    e_zero = goertzel_energy(window_start, SAMPLES_PER_BIT, coeff_zero);
    e_one  = goertzel_energy(window_start, SAMPLES_PER_BIT, coeff_one);

    /* Guard against silence (needed for preamble find) */
    if (e_zero + e_one < 1.0)
        return -1;

    /* Return one with greater energy */
    return (e_one > e_zero) ? 1 : 0;
}

double bit_energy_diff(const short *window_start)
{
    double e_zero, e_one;
    init_coeffs();

    /* Calculate energy of either bit */
    e_zero = goertzel_energy(window_start, SAMPLES_PER_BIT, coeff_zero);
    e_one  = goertzel_energy(window_start, SAMPLES_PER_BIT, coeff_one);

    /* Return energy diff */
    return e_one - e_zero;
}
