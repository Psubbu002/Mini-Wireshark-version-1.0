/*
 * File: mac.c
 * Description:
 * print MAC format
 */

#include "mac.h"
#include "logger.h"

void print_mac(log_type_t type,  const char *label, const unsigned char *mac)
{
	logger_log(type, "%s = %02X:%02X:%02X:%02X:%02X:%02X",
               label,
               mac[0], mac[1], mac[2],
               mac[3], mac[4], mac[5]);
}
