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
        /* TODO: PUT THIS INTO encoder.c WHEN THIS METHOD RETURNS 2 */
        free(samples);
        fprintf(stderr, "Invalid output destination!\n");
        return 2;
    }

    /* CONTINUE ... */
}
