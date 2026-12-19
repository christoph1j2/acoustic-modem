/* encoder.c */

#include <string.h>

#include "encoder.h"
#include "crc-32.h"
#include "hamming-interleave.h"
#include "dsp.h"
#include "wav-io.h"

/* TODO: Replace magic numbers with DEFINE wherever possible */

/* Helper method to get total bit count */
int get_raw_bits_length(int length)
{
    int end_padding = 0;

    /* Calculate end zero padding */
    if (((4 + length + 4) % 4)) /* padding needs to be added if mod4 != 0 */
        end_padding = 4 - ((4 + length + 4) % 4);

    return (4 + length + 4 + end_padding) * 8; /* length (4B) + data (nB) + CRC (4B) + 0-3B */
}

/**
 * Helper method to extract bits from file data and construct the code block (array of raw bits)
 */
unsigned char *extract_bits(unsigned char *data, int length)
{
    int raw_bits_length, pos, bit, i;
    unsigned long crc;
    unsigned char *raw_bits = NULL;

    /* Calculate CRC-32 checksum */
    crc = calculate_crc32(data, length);

    /* Allocate raw bits array */
    raw_bits_length = get_raw_bits_length(length);
    raw_bits = (unsigned char *)calloc(raw_bits_length, 1); /* calloc so that we dont have to fill the padding */
    if (raw_bits == NULL)                                   /* check if malloc functioned correctly */
    {
        fprintf(stderr, "Failed to allocate");
        return NULL;
    }

    /* Now fill up the array */
    pos = 0; /* position in raw_bits */

    /* First loop over LENGTH */
    printf("\nLength: \n0b");
    for (bit = 31; bit >= 0; bit--)
    {
        raw_bits[pos] = (length >> bit) & 1UL;
        printf("%d", raw_bits[pos]);
        pos++;
    }

    /* Then loop over DATA */
    printf("\nData: (%dB) \n0b", length);
    for (i = 0; i < length; i++)
    {
        for (bit = 7; bit >= 0; bit--)
        {
            raw_bits[pos] = (data[i] >> bit) & 1UL;
            printf("%d", raw_bits[pos]);
            pos++;
        }
    }

    /* Lastly loop over CRC */
    printf("\nCRC-32: \n0b");
    for (bit = 31; bit >= 0; bit--)
    {
        raw_bits[pos] = (crc >> bit) & 1UL;
        printf("%d", raw_bits[pos]);
        pos++;
    }

    /* No need to loop over PADDING, handled by calloc*/
    printf("\n-------------\n");

    return raw_bits;
}

/* Prepends the preamble and sync to the encoded and interleaved bits */
unsigned char *create_frame(unsigned char *encoded_bits, int data_length)
{
    int i, pos = 0, encoded_bits_length, frame_length;
    unsigned char *frame = NULL;
    unsigned short sync = 0x2DD4; /* 16 bit */

    encoded_bits_length = (get_encoded_bits_length(get_raw_bits_length(data_length)));
    frame_length = 32 + 16 + encoded_bits_length;
    frame = (unsigned char *)malloc(frame_length);
    if (!frame)
    {
        fprintf(stderr, "Failed to allocate");
        return NULL;
    }

    printf("Preamble: \n0b");
    /* Put preamble into frame (32b) */
    for (i = 0; i < 32; i++)
    {
        frame[pos] = i % 2;
        printf("%d", frame[pos]);
        pos++;
    }
    printf("\nSync: \n0b");
    /* Put sync into frame (16b) */
    for (i = 15; i >= 0; i--)
    {
        frame[pos] = (sync >> i) & 1;
        printf("%d", frame[pos]);
        pos++;
    }
    /* Copy encoded bits into frame at pos */
    memcpy(&frame[pos], encoded_bits, encoded_bits_length);
    printf("\nFinal frame: \n0b");
    for (i = 0; i < frame_length; i++)
        printf("%d", frame[i]);

    printf("\n-----------------\n");

    return frame;
}

/**
 * Method for encoding input file into output WAV file
 */
int encode_file(char *in_path, char *out_path)
{
    FILE *input = NULL;
    int data_length, sample_count = 0, c, i = 0, wav_save;
    unsigned char *data = NULL, *raw_bits = NULL, *encoded_bits = NULL, *frame = NULL;
    short *samples = NULL;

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

    /* Load input file */
    input = fopen(in_path, "rb");

    /* Check if file even exists */
    if (input == NULL)
    {
        fprintf(stderr, "Input file not found!\n");
        return 1;
    }

    /* Check file size */
    fseek(input, 0L, SEEK_END);
    data_length = ftell(input);
    if (data_length <= 0 || data_length > 4096)
    {
        fprintf(stderr, "Invalid input size!\n");
        fclose(input);
        return 4;
    }
    rewind(input); /* move position to beginning */

    /* Copy bytes from file to memory */
    data = (unsigned char *)malloc(data_length);
    if (data == NULL) /* check if malloc functioned correctly */
    {
        fprintf(stderr, "Failed to allocate");
        fclose(input);
        return EXIT_FAILURE;
    }

    while (i < data_length && (c = getc(input)) != EOF)
    {
        data[i] = (char)c; /* save char as first byte */
        i++;               /* move to next cell */
    }
    fclose(input);

    /* Construct code (length(BE)-data-crc32(BE)) */
    raw_bits = extract_bits(data, data_length);
    free(data);
    data = NULL;
    if (raw_bits == NULL) /* check if malloc functioned correctly */
    {
        fprintf(stderr, "Failed to allocate");
        return EXIT_FAILURE;
    }

    /* Hamming & interleave */
    encoded_bits = construct_code(raw_bits, get_raw_bits_length(data_length));
    if (!encoded_bits)
    {
        free(raw_bits);
        raw_bits = NULL;
        return EXIT_FAILURE;
    }

    printf("\n-----------------\n");

    /* Build the entire frame (w/ preamble & sync) */
    frame = create_frame(encoded_bits, data_length);
    if (!frame)
    {
        free(raw_bits);
        raw_bits = NULL;
        free(encoded_bits);
        encoded_bits = NULL;
        return EXIT_FAILURE;
    };

    /* Sample */
    samples = sample_bits(frame, 32 + 16 + get_encoded_bits_length(get_raw_bits_length(data_length)), &sample_count);
    if (!samples)
    {
        free(raw_bits);
        raw_bits = NULL;
        free(encoded_bits);
        encoded_bits = NULL;
        free(frame);
        frame = NULL;
        return EXIT_FAILURE;
    }

    /* Save to WAV + cleanup */
    wav_save = wav_write(out_path, samples, sample_count);

    free(raw_bits);
    raw_bits = NULL;
    free(encoded_bits);
    encoded_bits = NULL;
    free(frame);
    frame = NULL;
    free(samples);
    samples = NULL;

    if (!wav_save) /* if flag is zero (=>success) */
        fprintf(stdout, "Encoded %d B into %.2f s of audio.\n", data_length, sample_count / 44100.0);

    return wav_save;
}