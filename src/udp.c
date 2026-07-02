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
    stats_increment(LOG_UDP);
    struct udphdr *udp = (struct udphdr *)buffer;

    size_t udp_header_length = sizeof(struct udphdr);
    if (length < udp_header_length)
        return;

    const unsigned char *payload = buffer + udp_header_length;

    size_t payload_length = length - udp_header_length;

    logger_log(LOG_UDP ,"------ UDP Header ------");
    logger_log(LOG_UDP, "Source Port = %u (%s)", ntohs(udp->source), get_service_name(ntohs(udp->source)));

    logger_log(LOG_UDP, "Destination Port = %u (%s)", ntohs(udp->dest), get_service_name(ntohs(udp->dest)));

    logger_log(LOG_UDP , "Length = %u", ntohs(udp->len));
    logger_log(LOG_UDP, "Checksum = 0x%04X", ntohs(udp->check));

    if (payload_length > 0)
    {
	   if (ntohs(udp->source) == DNS_PORT || ntohs(udp->dest) == DNS_PORT)
	   {
		   parse_dns(payload, payload_length);
	   }
	   else
	   {
		   print_payload(payload, payload_length);
	   }
    }
}
