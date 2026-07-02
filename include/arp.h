#ifndef ARP_H
#define ARP_H

#include <stddef.h>

void parse_arp(const unsigned char *buffer, size_t length);

#endif
