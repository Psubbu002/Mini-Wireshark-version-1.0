/*
 * File: ssh.c
 * Description:
 * Parse the SSH banner
 */

#include "common.h"
#include "ssh.h"
#include "logger.h"
#include "stats.h"
void parse_ssh(const unsigned char *payload, size_t length)
{
	stats_increment(LOG_SSH);
	logger_log(LOG_SSH ,"==== SSH  Parser Invoked ====");

    	if (length >= 4 && memcmp(payload, "SSH-", 4) == 0)
    	{
		logger_log(LOG_SSH , "SSH Banner:");
        	printf("%.*s\n", (int)length, payload);
    	}
    	else
    	{
        	logger_log(LOG_SSH, "Encrypted SSH Packet");
    	}
}
