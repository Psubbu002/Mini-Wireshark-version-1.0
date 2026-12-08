/*
 * File: stats.c
 * Description:
 * intialize the statistics
 * increment the statistics by log types ,and
 * print the network statistics
 */

#include "common.h"
#include "stats.h"

static network_stats_t stats;

void stats_init(void)
{
    memset(&stats, 0, sizeof(stats));
}

void stats_increment_packets(void)
{
    stats.total_packets++;
}

void stats_increment(log_type_t type)
{
    switch (type)
    {
        case LOG_ETHERNET:
            stats.ethernet++;
            break;

        case LOG_ARP:
            stats.arp++;
            break;

        case LOG_IPV4:
            stats.ipv4++;
            break;

        case LOG_ICMP:
            stats.icmp++;
            break;

        case LOG_TCP:
            stats.tcp++;
            break;

        case LOG_UDP:
            stats.udp++;
            break;

        case LOG_DNS:
            stats.dns++;
            break;

        case LOG_HTTP:
            stats.http++;
            break;

        case LOG_TLS:
            stats.tls++;
            break;

        case LOG_SSH:
            stats.ssh++;
            break;

        default:
            break;
    }
}

void stats_print(void)
{

    printf("\n");
    printf("=========================================\n");
    printf("        Network Statistics\n");
    printf("=========================================\n");

    printf("Packets Captured : %llu\n\n", (unsigned long long)stats.total_packets);

    printf("Ethernet : %llu\n", (unsigned long long)stats.ethernet);

    printf("ARP      : %llu\n", (unsigned long long)stats.arp);

    printf("IPv4     : %llu\n\n", (unsigned long long)stats.ipv4);

    printf("ICMP     : %llu\n", (unsigned long long)stats.icmp);

    printf("TCP      : %llu\n",  (unsigned long long)stats.tcp);

    printf("UDP      : %llu\n\n", (unsigned long long)stats.udp);

    printf("DNS      : %llu\n", (unsigned long long)stats.dns);

    printf("HTTP     : %llu\n", (unsigned long long)stats.http);

    printf("TLS      : %llu\n", (unsigned long long)stats.tls);

    printf("SSH      : %llu\n", (unsigned long long)stats.ssh);

    printf("=========================================\n");
}
