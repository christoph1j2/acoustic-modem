/* decoder.c */

#include <stdio.h>
#include <stdlib.h>
#include "decoder.h"
#include "wav-io.h"

void find_preamble(short *samples, int *pos)
{
    int best_pos = 0;

    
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

    /* do something */
    find_preamble(samples, &pos);

    /* Final cleanup and return */
    free(samples);
    samples = NULL;

    return EXIT_FAILURE;
}
