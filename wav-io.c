/* wav-io.c */

#include <stdlib.h>
#include "wav-io.h"

#define DR_WAV_IMPLEMENTATION
#include "external/dr_wav.h"

int wav_write(const char *path, const short *samples, int sample_count)
{
    drwav_data_format format;
    drwav             wav;
    drwav_uint64      written;

    /* format desc */
    format.container     = drwav_container_riff; /* normal WAV file */
    format.format        = DR_WAVE_FORMAT_PCM;   /* non-compressed PCM */
    format.channels      = 1;                    /* mono */
    format.sampleRate    = 44100;                /* 44100 Hz */
    format.bitsPerSample = 16;                /* 16b/sample */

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
