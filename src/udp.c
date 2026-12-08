/*
 * File: udp.c
 * Description:
 * Parses UDP headers, logs UDP fields,
 * identifies DNS, and forwards payloads  to higher-layer parsers.
 */

#include "common.h"
#include "logger.h"
#include "udp.h"
#include "ipv4.h"
#include "dns.h"
#include "payload.h"
#include "ports.h"
#include "constants.h"
#include "stats.h"


void parse_udp(const unsigned char *buffer, size_t length)
{
    size_t udp_header_length = sizeof(struct udphdr);

    /* Validate the buffer before accessing the UDP header */
    if (buffer == NULL || length < udp_header_length)
        return;

    const struct udphdr *udp = (const struct udphdr *)buffer;

    uint16_t src_port = ntohs(udp->source);
    uint16_t dst_port = ntohs(udp->dest);
    uint16_t udp_len = ntohs(udp->len);
    uint16_t udp_check = ntohs(udp->check);

    stats_increment(LOG_UDP);

    const unsigned char *payload = buffer + udp_header_length;
    size_t payload_length = length - udp_header_length;

    logger_log(LOG_UDP, "------ UDP Header ------");

    logger_log(LOG_UDP, "Source Port = %u (%s)",
               src_port, get_service_name(src_port));

    logger_log(LOG_UDP, "Destination Port = %u (%s)",
               dst_port, get_service_name(dst_port));

    logger_log(LOG_UDP, "Length = %u", udp_len);
    logger_log(LOG_UDP, "Checksum = 0x%04X", udp_check);

    if (payload_length > 0)
    {
        if (src_port == DNS_PORT || dst_port == DNS_PORT)
            parse_dns(payload, payload_length);
        else
            print_payload(payload, payload_length);
    }
}
