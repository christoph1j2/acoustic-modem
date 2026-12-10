/* decoder.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decoder.h"
#include "wav-io.h"
#include "dsp.h"

void find_preamble(short *samples, int sample_count, int *pos)
{
    int i, j, matches = 0, best_matches = 0, best_pos = 0;
    double coeff_zero = goertzel_coeff(2200), coeff_one = goertzel_coeff(1200);

    /* Template to find preamble + sync */
    int sync_template[48] = {
        /* Preamble 32 bits */
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
        /* Sync 16 bits */
        0, 0, 1, 0, 1, 1, 0, 1,
        1, 1, 0, 1, 0, 1, 0, 0
    };

    /* maybe? todo check if correct. */
    for (i = 0; i < sample_count / 441; i++)
    {
        matches = 0;
        for (j = 0; j < 48; j++)
        {
            if (decode_bit_at(&samples[*pos + j * 441], coeff_zero, coeff_one) == sync_template[j])
                matches++;
            
            if (matches == 48)
            {
                return;
            } 
        }
        if (matches > best_matches)
        {
            best_matches = matches;
            best_pos = *pos;
        } 
        *pos += 441;
    }

    *pos = best_pos;
}

int decode_file(char *in_path, char *out_path)
{
    FILE *output = NULL;
    short *samples = NULL;
    int sample_count = 0, pos = 0, wav_extract;
    
    /* Sanity check */
    if (!in_path || !strlen(in_path))
    {
        fprintf(stderr, "Input file not found!\n");
        return 1;
    }
    if (!out_path || !strlen(out_path))
    {
        fprintf(stderr, "Output file not found!\n");
        return 1;
    }

    /* Try to read WAV file */
    wav_extract = wav_read(in_path, &samples, &sample_count);
    if (wav_extract) /* is not 0 */
    {
        return wav_extract;
    }

    printf("%d;%d\n", sample_count, wav_extract);

    /* Find start of preamble */
    find_preamble(samples, sample_count, &pos);
    printf("%d\n", pos);

    /* Add preamble samples count to pos */

    /* Start reading */
    /* Goertzel for 7 bits -> Parity-Check Matrix -> Flip bit @ syndrome -> ... TODO */

    /* Final cleanup and return */
    free(samples);
    samples = NULL;

    return EXIT_FAILURE;
}
