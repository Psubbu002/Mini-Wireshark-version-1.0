# Network Stack Analyzer (Mini Wireshark)

A lightweight packet analyzer written in **C**  using **Linux Raw Sockets**. This project captures Ethernet frames directly from the network interface, decodes multiple network protocols, logs protocol information, and maintains real-time network statistics.

The goal of this project is to understand how packets travel through the network stack by implementing protocol parsers instead of relying on existing packet analysis libraries.


## Features

* Capture packets using Linux Raw Sockets
* Parse Ethernet frames
* Parse ARP packets
* Parse IPv4 packets
* Parse ICMP packets
* Parse TCP segments
* Parse UDP datagrams
* Parse DNS packets
* Detect and parse HTTP traffic
* Detect TLS traffic
* Detect SSH traffic
* Display live protocol statistics
* Store logs in separate protocol-specific log files
* Modular and extensible architecture



## Supported Protocols

| Layer       | Protocol        |
| ----------- | --------------- |
| Data Link   | Ethernet        |
| Data Link   | ARP             |
| Network     | IPv4            |
| Network     | ICMP            |
| Transport   | TCP             |
| Transport   | UDP             |
| Application | DNS             |
| Application | HTTP            |
| Application | TLS (Detection) |
| Application | SSH (Detection) |


## Project Structure

```
network_stack/
│
├── include/
│   ├── arp.h
│   ├── common.h
│   ├── constants.h
│   ├── dns.h
│   ├── ethernet.h
│   ├── http.h
│   ├── icmp.h
│   ├── ipv4.h
│   ├── logger.h
│   ├── mac.h
│   ├── payload.h
│   ├── ports.h
│   ├── ssh.h
│   ├── stats.h
│   ├── tcp.h
│   ├── tls.h
│   ├── udp.h
│   └── utils.h
│
├── logs/
│   ├── arp.log
│   ├── dns.log
│   ├── ethernet.log
│   ├── http.log
│   ├── icmp.log
│   ├── ipv4.log
│   ├── network.log
│   ├── ssh.log
│   ├── tcp.log
│   ├── tls.log
│   └── udp.log
│
├── src/
│   ├── arp.c
│   ├── dns.c
│   ├── ethernet.c
│   ├── http.c
│   ├── icmp.c
│   ├── ipv4.c
│   ├── logger.c
│   ├── mac.c
│   ├── main.c
│   ├── payload.c
│   ├── ports.c
│   ├── ssh.c
│   ├── stats.c
│   ├── tcp.c
│   ├── tls.c
│   ├── udp.c
│   └── utils.c
│
├── Makefile
└── README.md
```



## Architecture

```
                    Raw Socket
                        │
                        ▼
               Ethernet Parser
                ┌──────────────┐
                │              │
                ▼              ▼
             ARP Parser     IPv4 Parser
                                 │
                ┌────────────────┼───────────────┐
                ▼                ▼               ▼
            ICMP Parser      TCP Parser     UDP Parser
                                 │               │
                    ┌────────────┼──────┐        ▼
                    ▼            ▼      ▼    DNS Parser
               HTTP Parser   TLS Parser SSH Parser
```


## How It Works

1. Creates a Linux raw socket.
2. Receives Ethernet frames directly from the network interface.
3. Parses the Ethernet header.
4. Dispatches packets to the corresponding protocol parser.
5. Extracts important protocol fields.
6. Logs protocol information into dedicated log files.
7. Updates protocol statistics after every captured packet.


## Building

Compile the project:

```bash
make
```

Clean object files:

```bash
make clean
```



## Running

Run with root privileges because raw sockets require administrative access.

```bash
sudo make run
```

or

```bash
sudo ./build/network_stack
```


## Sample Statistics

```
=========================================
        Network Statistics
=========================================
Packets Captured : 120

Ethernet : 120
ARP      : 5
IPv4     : 115

ICMP     : 18
TCP      : 72
UDP      : 25

DNS      : 20
HTTP     : 6
TLS      : 54
SSH      : 2
=========================================
```



## Log Files

Each protocol maintains its own log file.

```
logs/

ethernet.log
arp.log
ipv4.log
icmp.log
tcp.log
udp.log
dns.log
http.log
tls.log
ssh.log
network.log
```

Example:

```
[2026-07-02 13:41:43] HTTP Request
GET / HTTP/1.1
Host: example.com
User-Agent: Mozilla/5.0
```



## Technologies Used

* C Programming Language
* Linux Raw Sockets
* POSIX Socket API
* Ethernet Protocol
* TCP/IP Networking
* GNU Make
* GCC



## Learning Outcomes

This project demonstrates knowledge of:

* Systems Programming
* Network Programming
* Socket Programming
* Ethernet Frame Processing
* Packet Parsing
* TCP/IP Protocol Stack
* Binary Data Parsing
* Logging Systems
* Modular Software Design
* Linux Programming



## Future Improvements

* IPv6 support
* DHCP parser
* FTP parser
* SMTP parser
* POP3 parser
* IMAP parser
* NTP parser
* SIP parser
* PCAP file support
* Packet filtering
* Command-line options
* ncurses-based live dashboard
* Colored terminal output
* Protocol graphs
* JSON log export
* Packet search and filtering



## Author

**Subbalakshumma Pabbuleti**

Mini Wireshark implemented in C using Linux Raw Sockets for educational purposes.

