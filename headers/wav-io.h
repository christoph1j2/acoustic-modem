/* wav-io.h */

#ifndef __WAV_IO_H__
#define __WAV_IO_H__

/* Write an array of mono samples (44 100 Hz) to WAV file. */
int wav_write(const char *path, const short *samples, int sample_count);

/* Loads WAV and check params (mono, 44 100 Hz, 16bit PCM). */
int wav_read(const char *path, short **out_samples, int *out_count);

#endif
