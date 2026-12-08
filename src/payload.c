/*
 * File: payload.c
 * Description:
 * print the payload for TCP and logs the payloads
 */

#include "common.h"
#include "payload.h"
#include "constants.h"
#include "logger.h"

void print_payload(const unsigned char *payload, unsigned int length)
{
    unsigned int i, j;
    for (i = 0; i < length; i += BYTES_PER_LINE)
    {
        char line[128];
        int pos = 0;
        pos += sprintf(line + pos, "%04X  ", i);

        for (j = 0; j < BYTES_PER_LINE; j++)
        {
            if (i + j < length)
                pos += sprintf(line + pos, "%02X ", payload[i + j]);
            else
                pos += sprintf(line + pos, "   ");
        }

        pos += sprintf(line + pos, " ");
        for (j = 0; j < BYTES_PER_LINE && i + j < length; j++)
        {
            unsigned char c = payload[i + j];
            line[pos++] = (c >= 32 && c <= 126) ? c : '.';
        }
        line[pos] = '\0';
        logger_log(LOG_TCP,"%s", line);
    }
}
