#ifndef STATS_H
#define STATS_H

#include <stdint.h>
#include "logger.h"

typedef struct
{
    uint64_t total_packets;

    uint64_t ethernet;
    uint64_t arp;
    uint64_t ipv4;

    uint64_t icmp;
    uint64_t tcp;
    uint64_t udp;

    uint64_t dns;
    uint64_t http;
    uint64_t tls;
    uint64_t ssh;

} network_stats_t;

void stats_init(void);
void stats_increment(log_type_t type);
void stats_increment_packets(void);
void stats_print(void);

#endif
