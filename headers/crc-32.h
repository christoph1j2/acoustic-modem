/* crc-32.h */

#ifndef __CRC_32_H__
#define __CRC_32_H__

/**
 * @brief Calculates the CRC-32 checksum from data.
 * 
 * @param data Pointer to the data for the CRC-32 to be calculated from.
 * @param length Size of 'data' in bytes.
 * @return unsigned long CRC-32 checksum.
 */
unsigned long calculate_crc32(const unsigned char *data, int length);

#endif
