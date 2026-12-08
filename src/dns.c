/*
 * File: dns.c
 * Description:
 * Parses DNS headers, logs DNS fields,
 */

#include "common.h"
#include "dns.h"
#include "logger.h"
#include "stats.h"
struct dns_header
{
    uint16_t id;
    uint16_t flags;
    uint16_t qdcount;
    uint16_t ancount;
    uint16_t nscount;
    uint16_t arcount;
};

void parse_dns(const unsigned char *payload, size_t length)
{
    stats_increment(LOG_DNS);
    if (length < sizeof(struct dns_header))
        return;

    const struct dns_header *dns = (const struct dns_header *)payload;

    logger_log(LOG_DNS, "==== DNS Parser Invoked ====");
    logger_log(LOG_DNS, "Transaction ID = 0x%04X", ntohs(dns->id));
    logger_log(LOG_DNS,  "Flags = 0x%04X", ntohs(dns->flags));
    logger_log(LOG_DNS, "Questions = %u", ntohs(dns->qdcount));
    logger_log(LOG_DNS, "Answer RRs = %u", ntohs(dns->ancount));
    logger_log(LOG_DNS, "Authority RRs = %u", ntohs(dns->nscount));
    logger_log(LOG_DNS, "Additional RRs = %u", ntohs(dns->arcount));
    
}
