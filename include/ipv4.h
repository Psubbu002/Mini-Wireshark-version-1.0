#ifndef IPV4_H
#define IPV4_H

#include <stddef.h>

void parse_ipv4(const unsigned char *buffer,
                size_t length);

#endif
