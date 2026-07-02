#ifndef LOGGER_H
#define LOGGER_H

typedef enum
{
    LOG_NETWORK,
    LOG_ETHERNET,
    LOG_ARP,
    LOG_IPV4,
    LOG_ICMP,
    LOG_TCP,
    LOG_UDP,
    LOG_DNS,
    LOG_HTTP,
    LOG_TLS,
    LOG_SSH
} log_type_t;

void logger_init(void);
void logger_close(void);

void logger_log(log_type_t type, const char *fmt, ...);

#endif
