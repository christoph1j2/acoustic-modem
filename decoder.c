/* decoder.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decoder.h"
#include "wav-io.h"
#include "dsp.h"
#include "matrix.h"

#define SAMPLES_PER_BIT 441
#define PREAMBLE_SYNC_BIT_COUNT 48

void find_preamble(short *samples, int sample_count, int *pos)
{
    int i, j, matches = 0, best_matches = 0, best_pos = 0;

    /* Template to find preamble + sync */
    int sync_template[PREAMBLE_SYNC_BIT_COUNT] = {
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
    for (i = 0; i < sample_count / SAMPLES_PER_BIT; i++)
    {
        matches = 0;
        for (j = 0; j < PREAMBLE_SYNC_BIT_COUNT; j++)
        {
            if (decode_bit_at(&samples[*pos + j * SAMPLES_PER_BIT]) == sync_template[j])
                matches++;
            
            if (matches == PREAMBLE_SYNC_BIT_COUNT)
            {
                return;
            } 
        }
        if (matches > best_matches)
        {
            best_matches = matches;
            best_pos = *pos;
        } 
        *pos += SAMPLES_PER_BIT;
    }

    *pos = best_pos;
}

int extract_length(short *samples, int *pos)
{
    int row, col;
    unsigned char *decoded_bits = NULL;
    matrix *extracted_bits  = NULL;

    /* Sanity check */
    if (!samples)
        return 0;

    extracted_bits = create_matrix(8, 7); /* just one block - 8 codewords, 7 bits each */
    if (!extracted_bits)
        return 0;

    /* Save length block into matrix */
    for (row = 0; row < 8; row++)
    {
        for (col = 0; col < 7; col++)
        {
            extracted_bits->items[row][col] = decode_bit_at(&samples[*pos + col * SAMPLES_PER_BIT]);
        }

        *pos += SAMPLES_PER_BIT;
    }

    /* Decode */
    decoded_bits = deconstruct_code(extracted_bits);
    
}

int decode_file(char *in_path, char *out_path)
{
    FILE *output = NULL;
    short *samples = NULL;
    int sample_count = 0, pos = 0, wav_extract, i, j, k, data_length = 0;
    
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
    printf("Preamble found @ sample: %d\n", pos);

    /* Add preamble samples count to pos */
    pos += PREAMBLE_SYNC_BIT_COUNT * SAMPLES_PER_BIT;
    printf("Encoded message starts @ sample: %d\n", pos);

    /* Start reading */
    /* Goertzel first 8x7 block (-> extract length)
        -> Goertzel for 7 bits 
        -> Parity-Check Matrix 
        -> Flip bit @ syndrome pos 
        -> repeat for 8 codewords 
        -> deinterleave 
        -> extract data bits (decode hamming) 
        -> append to out char stream
        -> save to file 
        */
    /* Extract length from first block */
    data_length = extract_length(samples, &pos);

    /* Final cleanup and return */
    free(samples);
    samples = NULL;

    return EXIT_FAILURE;
}
