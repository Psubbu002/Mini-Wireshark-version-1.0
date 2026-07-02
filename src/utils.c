#include "common.h"
#include "logger.h"

void print_separator(void)
{
    logger_log(LOG_NETWORK ,"----------------------------------------");
}

void print_packet_number(unsigned int packet_no)
{
    logger_log(LOG_NETWORK, "========== Packet #%u ==========", packet_no);
}
