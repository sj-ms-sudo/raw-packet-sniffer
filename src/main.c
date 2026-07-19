#include <stdio.h>
#include <stdlib.h>

#include "../include/socket.h"
#include "../include/capture.h"

int main(void)
{
    printf("=====================================\n");
    printf(" Raw Packet Sniffer - Phase 1\n");
    printf("=====================================\n\n");

    int sockfd = create_raw_socket();

    start_packet_capture(sockfd);

    close_raw_socket(sockfd);

    return EXIT_SUCCESS;
}