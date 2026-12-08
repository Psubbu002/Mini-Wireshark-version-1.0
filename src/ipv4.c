/*
 * File: ipv4.c
 * Description:
 * Implements IPv4 packet capture and parsing.
 * Dispatches packets to ICMP or TCP, or UDP parsers.
 */

#include "ipv4.h"
#include "logger.h"
#include "icmp.h"
#include "tcp.h"
#include "udp.h"
#include "stats.h"
#include "common.h"

void parse_ipv4(const unsigned char *buffer, size_t length)
{
    stats_increment(LOG_IPV4);
    logger_log(LOG_IPV4, "----IPv4 Parser Invoked----");

    struct iphdr *ip = (struct iphdr *)buffer;

    if(length < sizeof(struct iphdr))
    {
	    logger_log(LOG_IPV4, "invalid IPv4 Packet");
	    return;
    }

    logger_log(LOG_IPV4, "Version = %u", ip->version);

    logger_log(LOG_IPV4, "Header Length = %u Bytes", ip->ihl * 4);

    logger_log(LOG_IPV4, "Type Of Service = %u", ip->tos);

    logger_log(LOG_IPV4, "Total Length = %u", ntohs(ip->tot_len));

    logger_log(LOG_IPV4, "Identification = 0x%04X", ntohs(ip->id));

    logger_log(LOG_IPV4, "TTL = %u", ip->ttl);

    logger_log(LOG_IPV4, "Protocol = %u", ip->protocol);

    size_t ip_header_length = ip->ihl * 4;

    const unsigned char *payload = buffer + ip_header_length;

    size_t payload_length = ntohs(ip->tot_len) - ip_header_length;

    switch(ip->protocol)
    {
	    case IPPROTO_TCP:
		    logger_log(LOG_TCP, "IP Protocol = TCP");
		    parse_tcp(payload, payload_length);
		    break;
	    
	    case IPPROTO_UDP:
		    logger_log(LOG_UDP, "IP Protocol = UDP");
		    parse_udp(payload, payload_length);
		    break;

	    case IPPROTO_ICMP:
		    logger_log(LOG_ICMP, "IP Protocol = ICMP");
		    parse_icmp(payload, payload_length);
		    break;

	    default:
		    logger_log(LOG_IPV4 , "Unknown L4 Protocol");
    }

    logger_log(LOG_IPV4 ,"Header Checksum = 0x%04X", ntohs(ip->check));

    char src_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip->saddr, src_ip, sizeof(src_ip));
    logger_log(LOG_IPV4 , "Source IP = %s", src_ip);

    char dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip->daddr, dst_ip, sizeof(dst_ip));
    logger_log(LOG_IPV4 , "Destination IP = %s", dst_ip);
}
