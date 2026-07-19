#include <stdio.h>

#include "../include/hex_dump.h"

void print_hex_dump(const unsigned char *buffer, int length)
{
    for (int i = 0; i < length; i++)
    {
        printf("%02X ", buffer[i]);

        if ((i + 1) % 16 == 0)
        {
            printf("\n");
        }
    }

    if (length % 16 != 0)
    {
        printf("\n");
    }
}