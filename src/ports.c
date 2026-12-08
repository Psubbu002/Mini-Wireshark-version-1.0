/*
 * File: ports.c
 * Description:
 * to get the service name by port numbers
 */

#include "common.h"

const char *get_service_name(unsigned short port)
{
    switch (port)
    {
        case 20:
        case 21:
            return "FTP";

        case 22:
            return "SSH";

        case 23:
            return "TELNET";

        case 25:
            return "SMTP";

        case 53:
            return "DNS";

        case 67:
        case 68:
            return "DHCP";

        case 69:
            return "TFTP";

        case 80:
            return "HTTP";

        case 110:
            return "POP3";

        case 123:
            return "NTP";

        case 143:
            return "IMAP";

        case 161:
            return "SNMP";

        case 389:
            return "LDAP";

        case 443:
            return "HTTPS";

        case 465:
            return "SMTPS";

        case 587:
            return "SMTP Submission";

        case 993:
            return "IMAPS";

        case 995:
            return "POP3S";

        case 3306:
            return "MySQL";

        case 3389:
            return "RDP";

        case 5432:
            return "PostgreSQL";

        case 6379:
            return "Redis";

        case 8080:
            return "HTTP Alternate";

        default:
            return "Unknown";
    }
}
