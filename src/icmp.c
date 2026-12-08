/*
 * File: icmp.c
 * Description:
 * Parses ICMP  headers, logs ICMP fields,
 */

#include "logger.h"
#include "icmp.h"
#include "ipv4.h"
#include "stats.h"
#include "common.h"
void parse_icmp(const unsigned char *buffer, size_t length)
{
    stats_increment(LOG_ICMP);
    logger_log(LOG_ICMP, "---ICMP Parser Invoked---");

    struct icmphdr *icmp = (struct icmphdr *)buffer;

    if (length < sizeof(struct icmp))
    {
            logger_log(LOG_ICMP, "Invalid icmp  Packet");
            return;
    }

    logger_log(LOG_ICMP, "Type  = %u", icmp->type);
    logger_log(LOG_ICMP, "Code  = %u", icmp->code);
    logger_log(LOG_ICMP, "Checksum  = %u",ntohs(icmp->checksum));
    logger_log(LOG_ICMP, "Identifier  = 0x%04X",ntohs(icmp->un.echo.id));
    logger_log(LOG_ICMP, "Sequence number = %u ", ntohs(icmp->un.echo.sequence));
}
