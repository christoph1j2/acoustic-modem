/* crc-32.c */

#include "../headers/crc-32.h"

unsigned long calculate_crc32(const unsigned char *data, int length)
{
    int i, bit;

    unsigned long crc = 0xFFFFFFFFUL;

    for (i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (bit = 0; bit < 8; bit++)
        {
            if (crc & 1UL)
                crc = (crc >> 1) ^ 0xEDB88320UL;
            else
                crc = crc >> 1;
        }
    }

    return ~crc & 0xFFFFFFFFUL;
}
