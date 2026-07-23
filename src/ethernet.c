#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

#include "ethernet.h"

struct ethernet_header
{
    uint8_t destination[6];
    uint8_t source[6];
    uint16_t ethertype;
} __attribute__((packed));

void parse_ethernet_frame(const uint8_t *buffer,int length){
    if (length < (int)sizeof(struct ethernet_header))
    {
        printf("Frame too small.\n");
        return;
    }

    const struct ethernet_header *eth = (const struct ethernet_header *)buffer;

    printf("\n========================================\n");

    printf("Destination : %02x:%02x:%02x:%02x:%02x:%02x\n",
        eth->destination[0],eth->destination[1],
        eth->destination[2],eth->destination[3],
        eth->destination[4],eth->destination[5]
        );

    printf("Source: %02x:%02x:%02x:%02x:%02x:%02x\n",
        eth->source[0],eth->source[1],
        eth->source[2],eth->source[3],
        eth->source[4],eth->source[5]
        );
    
        switch(ntohs(eth->ethertype)){
            case 0x800:printf("EtherType: IPv4\n");
                        break;
            case 0x0806:printf("EtherType: ARP\n");
                        break;
            case 0x86DD:printf("EtherType: IPv6");
                        break;
            default:printf("EtherType: Unknown");
        };

    printf("========================================\n");
}

