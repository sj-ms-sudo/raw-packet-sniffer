#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_packet.h>
#include <net/ethernet.h>

#include "../include/socket.h"

int create_raw_socket(void)
{
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    printf("[+] Raw socket created successfully.\n");

    return sockfd;
}

void close_raw_socket(int sockfd)
{
    close(sockfd);
    printf("\n[+] Socket closed.\n");
}