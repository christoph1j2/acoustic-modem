/* constants.h */

#ifndef __CONSTANTS_H__
#define __CONSTANTS_H__

#define SAMPLE_RATE 44100.0     /* sample rate */
#define SAMPLES_PER_BIT 441     /* samples per one bit */
#define PREAMBLE_BIT_COUNT 32   /* preamble bit length */
#define SYNC_BIT_COUNT 16       /* sync word bit length */
#define LEN_BYTES 4             /* length prefix byte count */
#define CRC_BYTES 4             /* CRC postfix byte count */

#define MESSAGE_LENGTH 4        /* message length / data bit count */
#define CODEWORD_LENGTH 7       /* codeword length */
#define BLOCK_LENGTH 8          /* interleaving block length */

#endif
