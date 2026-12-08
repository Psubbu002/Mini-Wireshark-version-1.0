/*
 * File: tls.c
 * Description:
 * print the TLS and print the logs based on log types
 */

#include "common.h"
#include "tls.h"
#include "logger.h"
#include "stats.h"
void parse_tls(const unsigned char *payload, size_t length)
{
    stats_increment(LOG_TLS);
    if (length < 5)
        return;

    uint8_t type = payload[0];
    uint16_t version = (payload[1] << 8) | payload[2];
    uint16_t tls_length = (payload[3] << 8) | payload[4];

    logger_log(LOG_TLS, "==== TLS Parser Invoked ====");
    switch(type)
    {
        case 20:
            logger_log(LOG_TLS, "Content Type = Change Cipher Spec");
            break;

        case 21:
            logger_log(LOG_TLS ,"Content Type = Alert");
            break;

        case 22:
            logger_log(LOG_TLS, "Content Type = Handshake");
            break;

        case 23:
            logger_log(LOG_TLS, "Content Type = Application Data");
            break;

        default:
            logger_log(LOG_TLS, "Content Type = Unknown");
    }

    logger_log(LOG_TLS ,"Version = 0x%04X", version);
    logger_log(LOG_TLS,"Record Length = %u", tls_length);
}
