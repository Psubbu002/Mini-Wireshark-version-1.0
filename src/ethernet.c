#include "common.h"
#include "logger.h"
#include "ethernet.h"
#include "ipv4.h"
#include "arp.h"
#include "mac.h"
#include "utils.h"
#include "stats.h"

static void parse_ethernet(const unsigned char *buffer,ssize_t bytes);

static int sockfd = -1;

void ethernet_init(void)
{

    logger_log(LOG_ETHERNET,"Ethernet Module Initialized");

    sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sockfd < 0)
    {
        logger_log(LOG_ETHERNET, "Socket Creation Failed : %s",strerror(errno));
        return;
    }

    logger_log(LOG_ETHERNET, "Raw Socket Created");
    logger_log(LOG_ETHERNET, "Socket FD = %d", sockfd);
}
void ethernet_receive(void)
{
    unsigned char buffer[65536];
    ssize_t bytes;
    static unsigned long packet_count = 0;

    time_t last_update = 0;   // <-- Add this

    if (sockfd < 0)
    {
        logger_log(LOG_ETHERNET, "Invalid Socket");
        return;
    }

    logger_log(LOG_ETHERNET, "Waiting for packets on FD = %d", sockfd);

    while (1)
    {
        bytes = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);

        if (bytes < 0)
        {
            logger_log(LOG_ETHERNET,
                       "recvfrom() failed : %s",
                       strerror(errno));
            continue;
        }

        packet_count++;

        print_packet_number(packet_count);

        logger_log(LOG_ETHERNET,
                   "Packet Received (%zd bytes)",
                   bytes);

        parse_ethernet(buffer, bytes);

        time_t now = time(NULL);

        if (now != last_update)
        {
            last_update = now;
	    printf("\033[2J");   
	    printf("\033[H");
	    stats_print();
	    fflush(stdout);

        }
    }
}
/*
void ethernet_receive(void)
{
    unsigned char buffer[65536];
    ssize_t bytes;
    static unsigned long packet_count = 0;
    
    if (sockfd < 0)
    {
        logger_log(LOG_ETHERNET, "Invalid Socket");
        return;
    }

    logger_log(LOG_ETHERNET, "Waiting for packets on FD = %d", sockfd);

    while (1)
    {
        bytes = recvfrom(sockfd,buffer,sizeof(buffer),0,NULL,NULL);

        if (bytes < 0)
        {
            logger_log(LOG_ETHERNET,"recvfrom() failed : %s",strerror(errno));
            continue;
        }

	packet_count++;
	print_packet_number(packet_count);

	logger_log(LOG_ETHERNET, "Packet Received ( %zd bytes)", bytes);

	parse_ethernet(buffer, bytes);
	
	time_t now = time(NULL);
	if (now != last_update)
	{
		last_update = now;
		system("clear");
		stats_print();
	}
    }
}*/

static void parse_ethernet(const unsigned char *buffer,ssize_t bytes)
{
    stats_increment_packets();      
    stats_increment(LOG_ETHERNET);  

    stats_print();
    if (bytes < (ssize_t)sizeof(struct ethhdr))
    {
        logger_log(LOG_ETHERNET,"Invalid Ethernet Frame");
        return;
    }

    const struct ethhdr *eth = (const struct ethhdr *)buffer;
    uint16_t type = ntohs(eth->h_proto);

    print_mac(LOG_ETHERNET, "Destination MAC", eth->h_dest);
    print_mac(LOG_ETHERNET, "Source MAC", eth->h_source);
    logger_log(LOG_ETHERNET, "EtherType = 0x%04X", type);
    
    switch (ntohs(eth->h_proto))
    {
	    case ETH_P_IP:
		    logger_log(LOG_IPV4, "Protocol = IPv4");
		    parse_ipv4(buffer + sizeof(struct ethhdr),bytes - sizeof(struct ethhdr));
		    break;
	    case ETH_P_ARP:
		    logger_log(LOG_ARP, "Sender MAC = ...");
		    parse_arp(buffer + sizeof(struct ethhdr), bytes - sizeof(struct ethhdr));
		    break;
	    default:
		    logger_log(LOG_ETHERNET, "Unknown Ethernet Protocol");
		    break;
    }
}


void ethernet_cleanup(void)
{
    if (sockfd >= 0)
    {
        close(sockfd);
        sockfd = -1;

        logger_log(LOG_ETHERNET, "Ethernet Socket Closed");
    }
}
