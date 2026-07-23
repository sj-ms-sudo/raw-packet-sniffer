#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

#include "../include/capture.h"
#include "../include/hex_dump.h"
#include "../include/ethernet.h"

#define BUFFER_SIZE 65536

void start_packet_capture(int sockfd)
{
    unsigned char buffer[BUFFER_SIZE];

    printf("[+] Waiting for packets...\n\n");

    while (1)
    {
        ssize_t packet_size = recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE,
            0,
            NULL,
            NULL);

        if (packet_size < 0)
        {
            perror("recvfrom");
            continue;
        }

        printf("=========================================\n");
        printf("Packet Size : %ld bytes\n", packet_size);
        printf("=========================================\n");

        parse_ethernet_frame(buffer, (int)packet_size);

        printf("\n");
    }
}