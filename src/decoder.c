/* decoder.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/decoder.h"
#include "../headers/wav-io.h"
#include "../headers/dsp.h"
#include "../headers/matrix.h"
#include "../headers/hamming-interleave.h"
#include "../headers/crc-32.h"
#include "../headers/constants.h"

#define PREAMBLE_SYNC_BIT_COUNT 48
#define ROUGH_SAMPLE_JUMP 49
#define BLOCK_BIT_COUNT 56

/**
 * @brief Computes the score of preamble starting at specific position.
 * 
 * @param[in] samples Pointer to the samples.
 * @param[in] pos Position of where to start scoring preamble.
 * @param[in] preamble_template Preamble template.
 * @param[in] sync_template Sync word template.
 * @return double Score of preamble starting at 'pos'.
 */
static double score_preamble_at(const short *samples, int pos, const int preamble_template[], const int sync_template[])
{
    int i;
    double score = 0.0, diff;

    /* preamble */
    for (i = 0; i < PREAMBLE_BIT_COUNT; i++)
    {
        diff = bit_energy_diff(&samples[pos + i * SAMPLES_PER_BIT]);
        score += (preamble_template[i] == 1) ? diff : -diff;
    }

    /* sync */
    for (i = 0; i < SYNC_BIT_COUNT; i++)
    {
        diff = bit_energy_diff(&samples[pos + (i + PREAMBLE_BIT_COUNT) * SAMPLES_PER_BIT]);
        score += (sync_template[i] == 1) ? diff : -diff;
    }

    return score;
}

/**
 * @brief Finds preamble start position by first rough sampling and then soft sampling by +- 49 around best found position through rough sample.
 * 
 * @param[in] samples Pointer to samples.
 * @param[in] sample_count Total number of samples
 * @return int Preamble start sample index, or -1 if no valid frame is detected.
 */
static int find_preamble(const short *samples, int sample_count)
{
    int j, pos = 0, found = 0, sync_miss, pre_miss, best_pos = 0, start_idx = 0, end_idx = 0;
    double score = 0.0, best_score = 0.0;

    /* Template for preamble */
    const int preamble_template[PREAMBLE_BIT_COUNT] = 
    {
        /* Preamble 32 bits */
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 1, 0, 1, 0, 1,
    };

    /* Template to find sync */
    const int sync_template[SYNC_BIT_COUNT] =
    {
        /* Sync 16 bits */
        0, 0, 1, 0, 1, 1, 0, 1,
        1, 1, 0, 1, 0, 1, 0, 0
    };

    /* Find sync */
    /* Rough sample by jumping by 49 samples */
    for (pos = 0; pos + PREAMBLE_SYNC_BIT_COUNT * SAMPLES_PER_BIT <= sample_count; pos += ROUGH_SAMPLE_JUMP)
    {
        sync_miss = 0;
        pre_miss = 0;

        /* Loop over sync template */
        for (j = 0; j < SYNC_BIT_COUNT; j++)
        {
            /* increment sync_miss if bit doesnt align with bit in sync_template */
            if (decode_bit_at(&samples[pos + (j + PREAMBLE_BIT_COUNT) * SAMPLES_PER_BIT]) != sync_template[j]) /* read bits AFTER preamble, so j + PREAMBLE_BIT_COUNT */
                sync_miss++;

            if (sync_miss > 2) break; /* break if sync miss is greater than 2 */
        }
        if (sync_miss > 2) continue; /* we dont care about preamble, if there are more than 2 wrong bits in sync */

        /* Loop over preamble template */
        for (j = 0; j < PREAMBLE_BIT_COUNT; j++)
        {
            /* increment pre_miss if bit doesnt align with bit in preamble_template */
            if (decode_bit_at(&samples[pos + j * SAMPLES_PER_BIT]) != preamble_template[j])
                pre_miss++;

            if (pre_miss > 4) break; /* break if preamble miss is greater than 4 */
        }
        if (pre_miss > 4) continue; /* we cant continue if preamble has more than 4 wrong bits */

        /* Calculate score of position that got through both for loops */
        score = score_preamble_at(samples, pos, preamble_template, sync_template);
        /* if score is greater than last best score, save pos as best, score as best and found flag to 1*/
        if (score > best_score)
        {
            best_score = score;
            best_pos = pos;
            found = 1;
        }
    }
    /* If found flag has never been set, return -1 (no signal detected) */
    if (!found) return -1;

    /* Soft sample around best_pos (+-49) */
    start_idx = (best_pos - ROUGH_SAMPLE_JUMP < 0) ? 0 : best_pos - ROUGH_SAMPLE_JUMP;
    end_idx   = (best_pos + ROUGH_SAMPLE_JUMP + PREAMBLE_SYNC_BIT_COUNT * SAMPLES_PER_BIT > sample_count)
                ? sample_count - PREAMBLE_SYNC_BIT_COUNT * SAMPLES_PER_BIT
                : best_pos + ROUGH_SAMPLE_JUMP;

    best_score = 0;
    score = 0;
    for (pos = start_idx; pos <= end_idx; pos++)
    {
        /* Calculate score of position in soft sample */
        score = score_preamble_at(samples, pos, preamble_template, sync_template);
        /* if score is greater than last best score, save pos as best, score as best and found flag to 1*/
        if (score > best_score * (1.0 + 1e-9)) /* coefficient needed bc of double rounding errors */
        {
            best_score = score;
            best_pos = pos;
        }
    }

    /* Verify sync & preamble on final aligned position */
    sync_miss = 0;
    for (j = 0; j < SYNC_BIT_COUNT; j++)
        if (decode_bit_at(&samples[best_pos + (j + PREAMBLE_BIT_COUNT) * SAMPLES_PER_BIT]) != sync_template[j])
            sync_miss++;

    pre_miss = 0;
    for (j = 0; j < PREAMBLE_BIT_COUNT; j++)
        if (decode_bit_at(&samples[best_pos + j * SAMPLES_PER_BIT]) != preamble_template[j])
            pre_miss++;

    if (sync_miss > 2 || pre_miss > 4)
        return -1;

    return best_pos;
}

/**
 * @brief Extracts the length section of the encoded and interleaved code.
 * 
 * @param[in] samples Pointer to samples.
 * @param[in,out] pos Position in samples.
 * @return int Size of the data section in bytes.
 */
static int extract_length(const short *samples, int *pos)
{
    int row, col, i, bit;
    unsigned char *decoded_bits = NULL;
    unsigned long size;
    matrix *extracted_bits = NULL;

    /* Sanity check */
    if (!samples)
        return 0;

    extracted_bits = create_matrix(BLOCK_LENGTH, CODEWORD_LENGTH); /* just one block - 8 codewords, 7 bits each */
    if (!extracted_bits)
        return 0;

    /* Save length block into matrix */
    for (col = 0; col < CODEWORD_LENGTH; col++)
        for (row = 0; row < BLOCK_LENGTH; row++)
        {
            bit = decode_bit_at(&samples[*pos]);
            extracted_bits->items[row][col] = (bit < 0) ? 0 : bit;
            *pos += SAMPLES_PER_BIT;
        }

    /* Decode */
    decoded_bits = deconstruct_code(extracted_bits);
    if(!decoded_bits)
    {
        matrix_free(&extracted_bits);
        return 0;
    }

    /* Extract the size */
    size = 0;
    for (i = 0; i < LEN_BYTES * 8; i++)
    {
        size = (size << 1) | decoded_bits[i];
    }

    /* Cleanup and return */
    matrix_free(&extracted_bits);
    extracted_bits = NULL;
    free(decoded_bits);
    decoded_bits = NULL;

    return size;
}

/**
 * @brief Decodes a bit at position in samples with edge case where 'pos' + 441 is more than total sample_count
 * 
 * @param[in] samples Pointer to samples.
 * @param[in] sample_count Total sample count.
 * @param[in] pos Position in samples.
 * @return int Decoded bit (0 or 1) at position 'pos', or -1 on silence / out of range.
 */
static int decode_bit(const short *samples, int sample_count, int pos)
{
    short buffer[SAMPLES_PER_BIT];
    int remaining;

    /* if pos + 441 is less than total sample_count, then decode normally */
    if (pos + SAMPLES_PER_BIT <= sample_count)
        return decode_bit_at(&samples[pos]);

    /* else check how much remains until end of samples */
    remaining = sample_count - pos;
    if (remaining <= 0)
        return -1;

    /* and decode buffer, where the remaining samples are, padded with zeroes on the end */
    memset(buffer, 0, sizeof(buffer));
    memcpy(buffer, &samples[pos], (int)remaining * sizeof(short));
    return decode_bit_at(buffer);
}

/**
 * @brief Extracts the data section of the encoded and interleaved code.
 * 
 * @param[in] samples Pointer to samples.
 * @param[in] sample_count Total sample count.
 * @param[in] block_count Total 56bit block count.
 * @param[in] data_length Size of data section in bytes.
 * @param[in,out] pos Position in samples.
 * @param[out] crc CRC extracted from the last section.
 * @return unsigned char* Pointer to the extracted data.
 */
static unsigned char *extract_data(const short *samples, int sample_count, int block_count, int data_length, int *pos, unsigned long *crc)
{
    unsigned char *decoded_bits = NULL, *data = NULL, byte;
    int i, bit = 0, block, row, row_count = block_count * 8, col;
    matrix *extracted_bits = NULL;

    /* Sanity check */
    if (!samples) return NULL;

    /* initialize the matrix */
    extracted_bits = create_matrix(row_count, 7);
    if (!extracted_bits)
        return NULL;

    /* Save bits into matrix */
    for (block = 0; block < block_count; block++) /* Loop over a block */
        for (col = 0; col < CODEWORD_LENGTH; col++) /* Loop over the 7 bits */
            for (row = 0; row < BLOCK_LENGTH; row++) /* Loop over 8 codewords */
            {
                /* Save decoded bit on position block * 8 + row */
                bit = decode_bit(samples, sample_count, *pos);
                extracted_bits->items[block * 8 + row][col] = (bit < 0) ? 0 : bit;
                (*pos) += SAMPLES_PER_BIT;
            }

    /* Decode the bits */
    decoded_bits = deconstruct_code(extracted_bits);
    if(!decoded_bits)
    {
        matrix_free(&extracted_bits);
        return NULL;
    }

    /* Pack data_length bytes from decoded bits into data */
    data = (unsigned char *)malloc(data_length);
    if (!data)
    {
        fprintf(stderr, "Failed to allocate.\n");
        matrix_free(&extracted_bits);
        free(decoded_bits);
        return NULL;
    }
    for (i = 0; i < data_length; i++)
    {
        byte = 0;
        for (bit = 0; bit < 8; bit++)
            byte = (byte << 1) | decoded_bits[i * 8 + bit];
        data[i] = byte;
    }

    /* Read CRC-32 right after data bits */
    *crc = 0;
    for (i = 0; i < CRC_BYTES * 8; i++)
        *crc = (*crc << 1) | decoded_bits[data_length * 8 + i];

    /* Cleanup and return */
    matrix_free(&extracted_bits);
    extracted_bits = NULL;
    free(decoded_bits);
    decoded_bits = NULL;

    return data;
}

int decode_file(const char *in_path, const char *out_path)
{
    FILE *output = NULL;
    short *samples = NULL;
    unsigned char *extracted_data = NULL;
    unsigned long crc32, crc32_extr;
    int sample_count = 0, pos = 0, wav_extract, data_length = 0, block_count = 0, i;

    /* Sanity check */
    if (!in_path || !strlen(in_path))
    {
        fprintf(stderr, "Input file not found!\n");
        return 1;
    }
    if (!out_path || !strlen(out_path))
    {
        fprintf(stderr, "Invalid output destination!\n");
        return 2;
    }

    /* Try to read WAV file */
    wav_extract = wav_read(in_path, &samples, &sample_count);
    if (wav_extract) /* is not 0 */
    {
        return wav_extract;
    }

    /* Find start of preamble */
    pos = find_preamble(samples, sample_count);
    if (pos == -1)
    {
        fprintf(stderr, "No signal detected!\n");
        free(samples);
        return 20;
    }

    /* Add preamble samples count to pos */
    pos += PREAMBLE_SYNC_BIT_COUNT * SAMPLES_PER_BIT;

    /* Start reading */

    /* Check if there is anything after preamble */
    if (pos + BLOCK_BIT_COUNT * SAMPLES_PER_BIT > sample_count)
    {
        fprintf(stderr, "Corrupted data!\n");
        free(samples);
        return 21;
    }

    /* Extract length from first block */
    data_length = extract_length(samples, &pos);
    if (data_length < 1 || data_length > 4096) /* Check if empty or if it exceeds max size */
    {
        fprintf(stderr, "Corrupted data!\n");
        free(samples);
        return 21;
    }

    /* Check if there are enough samples left in samples (since recordxing could be cut off ) */
    block_count = (LEN_BYTES + data_length + CRC_BYTES + 3) / 4; /* + 3 is a trick so that expression acts as `ceil` function */
    if (sample_count + ROUGH_SAMPLE_JUMP < pos + (block_count - 1) * BLOCK_BIT_COUNT * SAMPLES_PER_BIT)
    {
        fprintf(stderr, "Corrupted data!\n");
        free(samples);
        return 21;
    }

    /* We extract data from k-1 blocks (56x goertzel -> deinterleave -> parity check fix) */
    extracted_data = extract_data(samples, sample_count, block_count - 1, data_length, &pos, &crc32_extr);
    if (!extracted_data)
    {
        free(samples);
        return EXIT_FAILURE;
    }

    /* From extracted data we take `data_length` B of data, calculate their crc-32 & compare with the 4B crc-32 from last block of extracted_data */
    crc32 = calculate_crc32(extracted_data, data_length);

    if (crc32 != crc32_extr)
    {
        fprintf(stderr, "Corrupted data!\n");
        free(samples);
        free(extracted_data);
        return 21;
    }

    /* write to file */
    output = fopen(out_path, "wb");
    if (!output)
    {
        fprintf(stderr, "Invalid output destination!\n");
        free(samples);
        free(extracted_data);
        return 2;
    }

    for (i = 0; i < data_length; i++)
        fputc(extracted_data[i], output);

    /* Final cleanup and return */
    fclose(output);
    free(samples);
    samples = NULL;
    free(extracted_data);
    extracted_data = NULL;

    fprintf(stdout, "Decoded %d B from %.2f s of audio.\n", data_length, sample_count / SAMPLE_RATE);

    return EXIT_SUCCESS;
}
