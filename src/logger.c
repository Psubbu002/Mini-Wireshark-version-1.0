/*
 * File: logger.c
 * Description:
 * initiate the logs, and adding logs based on log types
 * and closing the log
 */

#include "common.h"
#include "logger.h"

static FILE *log_files[11];
static const char *filenames[] =
{
    "logs/network.log",
    "logs/ethernet.log",
    "logs/arp.log",
    "logs/ipv4.log",
    "logs/icmp.log",
    "logs/tcp.log",
    "logs/udp.log",
    "logs/dns.log",
    "logs/http.log",
    "logs/tls.log",
    "logs/ssh.log"
};

void logger_init(void)
{
    mkdir("logs", 0755);
    if (mkdir("logs", 0755) == -1 && errno != EEXIST)
    {
	    perror("mkdir");
    }

    for (int i = 0; i < 11; i++)
    {
        log_files[i] = fopen(filenames[i], "w");
    }
}

void logger_log(log_type_t type, const char *fmt, ...)
{
    char timestamp[64];

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    strftime(timestamp, sizeof(timestamp), "[%Y-%m-%d %H:%M:%S]", tm);

    va_list args;

    /* Write to protocol log */
    if (log_files[type])
    {
        fprintf(log_files[type], "%s ", timestamp);

        va_start(args, fmt);
        vfprintf(log_files[type], fmt, args);
        va_end(args);

        fprintf(log_files[type], "\n");
        fflush(log_files[type]);
    }

    /* Write to network.log */
    if (type != LOG_NETWORK && log_files[LOG_NETWORK])
    {
        fprintf(log_files[LOG_NETWORK], "%s ", timestamp);

        va_start(args, fmt);
        vfprintf(log_files[LOG_NETWORK], fmt, args);
        va_end(args);

        fprintf(log_files[LOG_NETWORK], "\n");
        fflush(log_files[LOG_NETWORK]);
    }
}

void logger_close(void)
{
    for (int i = 0; i < 11; i++)
    {
        if (log_files[i])
            fclose(log_files[i]);
    }
}
