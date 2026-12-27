/* wav-io.c */

#include <stdio.h>
#include <stdlib.h>
#include "../headers/wav-io.h"

#define DR_WAV_IMPLEMENTATION
#include "../external/dr_wav.h"

int wav_write(const char *path, const short *samples, int sample_count)
{
    drwav_data_format format;
    drwav wav;
    drwav_uint64 written;

    /* format desc */
    format.container = drwav_container_riff; /* normal WAV file */
    format.format = DR_WAVE_FORMAT_PCM;      /* non-compressed PCM */
    format.channels = 1;                     /* mono */
    format.sampleRate = 44100;               /* 44100 Hz */
    format.bitsPerSample = 16;               /* 16b/sample */

    /* open output file after data init */
    if (!drwav_init_file_write(&wav, path, &format, NULL))
    {
        fprintf(stderr, "Invalid output destination!\n");
        return 2;
    }

    /* write the samples arr */
    written = drwav_write_pcm_frames(&wav, (drwav_uint64)sample_count, samples); /* copies data from samples into data part of file */

    /* finish header */
    drwav_uninit(&wav);

    if (written != (drwav_uint64)sample_count)
    {
        fprintf(stderr, "Invalid output destination!\n");
        return 2;
    }

    return EXIT_SUCCESS;
}

int wav_read(const char *path, short **out_samples, int *out_count)
{
    drwav wav;
    short *buffer;
    drwav_uint64 frames_read;
    FILE *check_in = NULL;

    /* Check existence of file */
    check_in = fopen(path, "rb");
    if (!check_in)
    {
        fprintf(stderr, "Input file not found!\n");
        return 1;
    }
    fclose(check_in);

    if (!drwav_init_file(&wav, path, NULL)) /* is valid wav? */
    {
        fprintf(stderr, "Invalid WAV file!\n");
        return 11;
    }

    if (!wav.totalPCMFrameCount) /* wav empty? if so - invalid wav */
    {
        drwav_uninit(&wav);
        fprintf(stderr, "Invalid WAV file!\n");
        return 11;
    }

    /* check params (table 1 in project assignment) */
    if (wav.translatedFormatTag != DR_WAVE_FORMAT_PCM ||
        wav.channels != 1 ||
        wav.sampleRate != 44100 ||
        wav.bitsPerSample != 16)
    {
        drwav_uninit(&wav);
        fprintf(stderr, "Unsupported WAV format!\n");
        return 10;
    }

    buffer = (short *)malloc(wav.totalPCMFrameCount * sizeof(short));
    if (!buffer)
    {
        drwav_uninit(&wav);
        fprintf(stderr, "Invalid WAV file!\n");
        return 11;
    }

    frames_read = drwav_read_pcm_frames_s16(&wav, wav.totalPCMFrameCount, buffer);
    drwav_uninit(&wav);

    if (!frames_read) /* 0 frames read */
    {
        free(buffer);
        fprintf(stderr, "Invalid WAV file!\n");
        return 11;
    }

    *out_samples = buffer;
    *out_count = (int)frames_read;

    return EXIT_SUCCESS;
}
