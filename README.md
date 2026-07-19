# Raw Packet Sniffer

A minimal Linux Raw Socket packet sniffer written entirely in C.

This project is being developed incrementally as a networking learning project.
Each phase introduces one new networking concept while keeping previous code
stable and understandable.

---

# Phase

Current Phase:

Phase 1 — Raw Packet Capture

Status:

Completed

---

# Objective

Create the smallest possible packet sniffer capable of capturing every Ethernet
frame received by the operating system and printing the raw packet bytes as
hexadecimal.

This phase intentionally avoids protocol parsing.

No Ethernet parsing.

No IPv4 parsing.

No TCP parsing.

No UDP parsing.

No filtering.

The purpose is only to understand Linux Raw Sockets and packet acquisition.

---

# Features

✔ Linux Raw Socket

✔ Receive packets using recvfrom()

✔ Print packets as hexadecimal

✔ Infinite capture loop

✔ Graceful socket cleanup

---

# Current Architecture

Application

↓

Raw Socket

↓

recvfrom()

↓

Packet Buffer

↓

Hex Dump Printer

↓

Terminal

---

# Folder Structure

include/

Public headers.

src/

Application source code.

docs/

Project documentation.

examples/

Example program output.

build/

Compiled binaries.

---

# Components

main.c

Starts the application.

Creates socket.

Starts packet capture.

Cleans resources.

---

socket.c

Creates Linux raw socket.

Returns socket descriptor.

Closes socket.

---

capture.c

Runs packet capture loop.

Receives packets.

Passes packet buffer to hex_dump().

---

hex_dump.c

Formats packet bytes into hexadecimal.

No protocol knowledge.

---

# Build

```bash
make
```

---

# Run

Requires root privileges.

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

```
Packet (74 bytes)

ff ff ff ff ff ff
5c 3a 45 ...
08 00
45 00 ...
```

---

# Learning Goals

Understand:

Linux Raw Sockets

AF_PACKET

SOCK_RAW

recvfrom()

Packet buffers

Network interfaces

Root privileges

CAP_NET_RAW

---

# What is NOT implemented

Ethernet frame parsing

MAC addresses

IPv4

ARP

TCP

UDP

ICMP

Checksums

Filtering

Statistics

Promiscuous mode

Multithreading

Logging

---

# Why?

Each phase should introduce only one major networking concept.

Keeping phases isolated makes debugging easier and provides a clear learning
path.

---

# Next Phase

Phase 2

Ethernet Frame Parsing

The packet buffer captured in Phase 1 will be decoded into:

Destination MAC

Source MAC

EtherType

Payload

The packet capture subsystem will remain unchanged.
Only protocol parsing will be added.