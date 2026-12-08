/*
 * File: arp.c
 * Description:
 * Parses ARP headers, logs ARP fields,
 */

#include "common.h"
#include "logger.h"
#include "ethernet.h"
#include "arp.h"
#include "mac.h"
#include "stats.h"

void parse_arp(const unsigned char *buffer, size_t length)
{
    stats_increment(LOG_ARP);
    if (length < sizeof(struct arphdr))
        return;

    struct arphdr *arp = (struct arphdr *)buffer;

    unsigned char *ptr = (unsigned char *)(arp + 1);

    unsigned char *sender_mac = ptr;
    ptr += 6;

    unsigned char *sender_ip = ptr;
    ptr += 4;

    unsigned char *target_mac = ptr;
    ptr += 6;

    unsigned char *target_ip = ptr;


    logger_log(LOG_ARP, "------ ARP Header ------");

    logger_log(LOG_ARP, "Hardware Type = %u", ntohs(arp->ar_hrd));

    logger_log(LOG_ARP, "Protocol Type = 0x%04X", ntohs(arp->ar_pro));

    logger_log(LOG_ARP, "Hardware Size = %u", arp->ar_hln);

    logger_log(LOG_ARP, "Protocol Size = %u", arp->ar_pln);

    logger_log(LOG_ARP, "Opcode = %u", ntohs(arp->ar_op));
   
    logger_log(LOG_ARP,   "Sender IP = %u.%u.%u.%u", sender_ip[0], sender_ip[1], sender_ip[2], sender_ip[3]);

    print_mac(LOG_ARP, "Sender MAC", sender_mac);

    logger_log(LOG_ARP,  "Target IP = %u.%u.%u.%u", target_ip[0], target_ip[1], target_ip[2], target_ip[3]);

    print_mac(LOG_ARP, "Target MAC", target_mac);
}
