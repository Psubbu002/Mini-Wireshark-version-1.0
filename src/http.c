/*
 * File: http.c
 * Description:
 * Parses http  headers, logs http  fields,
 */

#include "common.h"
#include "http.h"
#include "logger.h"
#include "stats.h"
void parse_http(const unsigned char *payload, size_t length)
{
    stats_increment(LOG_HTTP);

    if (payload == NULL || length == 0)
	    return;

    logger_log(LOG_HTTP, "HTTP Request Detected");
    char buffer[4096];

    if (length >= sizeof(buffer))
        length = sizeof(buffer) - 1;

    memcpy(buffer, payload, length);
    buffer[length] = '\0';

    if (strncmp(buffer, "GET ", 4) == 0 ||  strncmp(buffer, "POST ", 5) == 0 ||  strncmp(buffer, "PUT ", 4) == 0 || strncmp(buffer, "DELETE ", 7) == 0 ||
		  strncmp(buffer, "HEAD ", 5) == 0 ||  strncmp(buffer, "OPTIONS ", 8) == 0)
        logger_log(LOG_HTTP, "HTTP Request");

    else if (strncmp(buffer, "HTTP/", 5) == 0)
        logger_log(LOG_HTTP, "HTTP Response");

    else
        logger_log(LOG_HTTP, "Unknown HTTP Message");


    char *line = strtok(buffer, "\r\n");
    while (line != NULL)
    {
        logger_log(LOG_HTTP, "%s", line);

        if (strlen(line) == 0)
            break;

        line = strtok(NULL, "\r\n");
    }
}
