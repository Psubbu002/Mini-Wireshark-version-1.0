#ifndef ETHERNET_H
#define ETHERNET_H

/*  Initialize raw Ethernet socket. */
void ethernet_init(void);

/* Receive packets continuously from the raw socket. */
void ethernet_receive(void);

/* Parse Ethernet header and dispatch to protocol parser.  */
void ethernet_cleanup(void);

#endif
