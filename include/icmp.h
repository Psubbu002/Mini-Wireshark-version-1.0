#ifndef ICMP_H
#define ICMP_H
#include <stddef.h>

void parse_icmp(const unsigned char *buffer, size_t length);

#endif
