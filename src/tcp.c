#include "common.h"
#include "logger.h"
#include "tcp.h"
#include "ports.h"
#include "payload.h"
#include "ssh.h"
#include "tls.h"
#include "http.h"
#include "constants.h"
#include "stats.h"
void parse_tcp(const unsigned char *buffer, size_t length)
{
    stats_increment(LOG_TCP);
    char msg[256];

    if (length < sizeof(struct tcphdr))
    {
        logger_log(LOG_TCP, "TCP Packet Too Small");
        return;
    }

    const struct tcphdr *tcp = (const struct tcphdr *)buffer;
    size_t tcp_header_length = tcp->doff * 4;
    if (length < tcp_header_length)
	    return;

    const unsigned char *payload = buffer + tcp_header_length;
    size_t payload_length = length - tcp_header_length;

    uint16_t src_port = ntohs(tcp->source);
    uint16_t dst_port = ntohs(tcp->dest);

    uint32_t seq = ntohl(tcp->seq);
    uint32_t ack = ntohl(tcp->ack_seq);

    uint16_t window = ntohs(tcp->window);
    uint16_t checksum = ntohs(tcp->check);
    uint16_t urgent = ntohs(tcp->urg_ptr);

    uint8_t header_len = tcp->doff * 4;

    if (header_len < sizeof(struct tcphdr))
    {
        logger_log(LOG_TCP, "Invalid TCP Header Length");
        return;
    }

    if (header_len > length)
    {
        logger_log(LOG_TCP, "Incomplete TCP Header");
        return;
    }

    logger_log(LOG_TCP ,"------ TCP Header ------");


    const char *svc = get_service_name(src_port);
    if (svc)
        sprintf(msg, "Source Port = %u (%s)", src_port, svc);
    else
	    logger_log(LOG_TCP , "Source Port = %u (%s)", src_port, get_service_name(src_port));


    svc = get_service_name(dst_port);
    if (svc)
	    sprintf(msg, "Destination Port = %u (%s)", dst_port, svc);
    else
	    logger_log(LOG_TCP, "Destination Port = %u (%s)", dst_port,get_service_name(dst_port));

    sprintf(msg, "Sequence Number = %u", seq);
    logger_log(LOG_TCP , msg);


    sprintf(msg, "Acknowledgement Number = %u", ack);
    logger_log(LOG_TCP, msg);

    sprintf(msg, "Header Length = %u Bytes", header_len);
    logger_log(LOG_TCP, msg);

    sprintf(msg, "Payload Length = %zu Bytes", payload_length);
    logger_log(LOG_TCP,msg);

    
    char flags[128] = "";

    if (tcp->fin) 
	    strcat(flags, "FIN ");
    if (tcp->syn) 
	    strcat(flags, "SYN ");
    if (tcp->rst) 
	    strcat(flags, "RST ");
    if (tcp->psh) 
	    strcat(flags, "PSH ");
    if (tcp->ack) 
	    strcat(flags, "ACK ");
    if (tcp->urg) 
	    strcat(flags, "URG ");

#ifdef __FAVOR_BSD
    if (tcp->ece) 
	    strcat(flags, "ECE ");
    if (tcp->cwr) 
	    strcat(flags, "CWR ");
#endif

    if (flags[0] == '\0')
        strcpy(flags, "NONE");

    sprintf(msg, "Flags = %s", flags);
    logger_log(LOG_TCP, msg);

    sprintf(msg, "Window Size = %u", window);
    logger_log(LOG_TCP, msg);

    sprintf(msg, "Checksum = 0x%04X", checksum);
    logger_log(LOG_TCP, msg);

    sprintf(msg, "Urgent Pointer = %u", urgent);
    logger_log(LOG_TCP , msg);

    if (header_len > sizeof(struct tcphdr))
    {
        logger_log(LOG_TCP ,"TCP Options Length = %u Bytes", header_len - sizeof(struct tcphdr));
    }


    if(payload_length > 0)
    {
	    logger_log(LOG_TCP ,"TCP Payload Present");
	    print_payload(payload, payload_length);
   }

    if (ntohs(tcp->source) == HTTP_PORT || ntohs(tcp->dest) == HTTP_PORT)
    {
	    parse_http(payload, payload_length);
    }
    else if (ntohs(tcp->source) == HTTPS_PORT || ntohs(tcp->dest) == HTTPS_PORT)
    {
	    parse_tls(payload, payload_length);
    }
    else if (ntohs(tcp->source) == SSH_PORT || ntohs(tcp->dest) == SSH_PORT)
    {
	    parse_ssh(payload, payload_length);
    }
    else
    {
	    print_payload(payload, payload_length);
    }

}
