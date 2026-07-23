# Raw Packet Sniffer

A minimal Linux Raw Socket packet sniffer written entirely in C.

This project is being built incrementally as a networking learning project. Every phase introduces one new networking concept while keeping the existing code stable, understandable, and well isolated.

The goal is not to build a feature-rich sniffer immediately, but to understand how packets move from the Linux kernel to userspace and how network protocols are decoded layer by layer.

---

# Current Phase

**Phase 2 — Ethernet Frame Parsing**

**Status:** 🚧 In Progress

---

# Objective

Replace the hexadecimal packet dump with a real Ethernet frame parser.

Every captured frame is decoded manually by reading the Ethernet header directly from the received packet buffer.

For every packet, the program prints:

- Destination MAC Address
- Source MAC Address
- EtherType

No external networking libraries are used for parsing.

---

# Features

## Phase 1

- ✔ Linux Raw Socket (`AF_PACKET`)
- ✔ Receive packets using `recvfrom()`
- ✔ Infinite capture loop
- ✔ Graceful cleanup
- ✔ Root / `CAP_NET_RAW` support

## Phase 2

- ✔ Ethernet header parser
- ✔ Manual byte parsing
- ✔ Destination MAC extraction
- ✔ Source MAC extraction
- ✔ EtherType extraction

---

# Architecture

```
               Linux Kernel
                     │
              Raw Ethernet Frames
                     │
             AF_PACKET Raw Socket
                     │
               recvfrom()
                     │
             Packet Buffer (bytes)
                     │
          Ethernet Header Parser
                     │
     ┌───────────────┴───────────────┐
     │                               │
Destination MAC              Source MAC
     │                               │
     └───────────────┬───────────────┘
                     │
                 EtherType
                     │
               Terminal Output
```

---

# Project Structure

```text
raw-packet-sniffer/
│
├── build/
│   └── sniffer
│
├── docs/
│
├── examples/
│
├── include/
│   ├── capture.h
│   ├── ethernet.h
│   ├── hex_dump.h
│   └── socket.h
│
├── src/
│   ├── capture.c
│   ├── ethernet.c
│   ├── hex_dump.c
│   ├── main.c
│   └── socket.c
│
├── Makefile
├── README.md
└── .gitignore
```

---

# Components

## main.c

- Application entry point
- Creates raw socket
- Starts packet capture
- Cleans resources

---

## socket.c

- Creates Linux raw socket
- Returns socket descriptor
- Closes socket

---

## capture.c

- Receives packets
- Invokes Ethernet parser
- Runs capture loop

---

## ethernet.c

- Parses Ethernet header
- Extracts destination MAC
- Extracts source MAC
- Extracts EtherType

---

## hex_dump.c

Legacy debugging utility from Phase 1.

Still available for debugging but no longer used during normal packet processing.

---

# Build

```bash
make
```

---

# Run

Requires either root privileges or the `CAP_NET_RAW` capability.

```bash
sudo ./build/sniffer
```

or

```bash
sudo setcap cap_net_raw=eip ./build/sniffer

./build/sniffer
```

---

# Example Output

```text
========================================

Destination : ff:ff:ff:ff:ff:ff
Source      : 5c:3a:45:ab:12:90
EtherType   : 0x0800

========================================
```

---

# Learning Goals

This phase focuses on understanding:

- Ethernet frame layout
- Struct packing
- Manual byte parsing
- Network byte order
- `ntohs()`
- MAC address formatting
- Ethernet II frame format
- Bounds checking

---

# Implemented

- Raw sockets
- Packet capture
- Ethernet header parsing
- MAC address extraction
- EtherType decoding

---

# Not Yet Implemented

- IPv4 parsing
- ARP parsing
- IPv6 parsing
- TCP parsing
- UDP parsing
- ICMP parsing
- Checksums
- Packet filtering
- Statistics
- Promiscuous mode
- Multithreading
- PCAP export

---

# Roadmap

- ✅ Phase 1 — Raw Packet Capture
- 🚧 Phase 2 — Ethernet Frame Parsing
- ⬜ Phase 3 — IPv4 Parsing
- ⬜ Phase 4 — TCP Parsing
- ⬜ Phase 5 — UDP Parsing
- ⬜ Phase 6 — ICMP Parsing
- ⬜ Phase 7 — ARP Parsing
- ⬜ Phase 8 — Packet Statistics
- ⬜ Phase 9 — Basic Filtering
- ⬜ Phase 10 — Promiscuous Mode

---

# Design Philosophy

- Learn one networking concept per phase.
- Keep each phase independently understandable.
- Parse protocols manually whenever practical.
- Avoid unnecessary abstractions until the fundamentals are mastered.
- Prefer readability over cleverness.
