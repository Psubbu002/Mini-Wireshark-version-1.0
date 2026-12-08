#include <stdio.h>
#include "logger.h"
#include "ethernet.h"
#include "stats.h"
int main(void)
{
    logger_init();

    ethernet_init();

    stats_init();

    fflush(stdout);
    
    ethernet_receive();
    
    logger_close();

    return 0;
}
