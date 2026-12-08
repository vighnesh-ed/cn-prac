---
title: Computer Networks – Viva Preparation
course: Computer Networks (CS3213)
---

# Computer Networks – Viva Preparation

> [!tip] How to answer in a viva
> - **Answer in three parts:** a one-line definition, one example, then why it exists or where it is used. Stop there and let the examiner ask the next question.
> - **Expect a follow-up:** a "what" question is usually followed by a "why" or a "what is the difference between X and Y". The tables below put these next to each other.
> - **Offer to draw** when a diagram makes it faster (OSI layers, three-way handshake, CSMA/CD flow, DNS lookup, an IP header).
> - **If you are unsure,** say what you do know ("I know it works at the data link layer and uses …") instead of guessing a number.
> - **Use the tables by covering the right-hand column** and saying the answer aloud. Abbreviations are expanded at first use; section 9 lists them all.

---

## 1. Unit I – Data Communication and Network Fundamentals

### 1.1 Basics

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is a computer network? | A set of devices (nodes) connected by communication links so they can share data and resources, e.g. the lab's PCs connected through a switch. |
| What is data communication? | The exchange of data between two devices over a transmission medium. |
| Five components of data communication? | Message, sender, receiver, transmission medium, protocol. |
| What is a protocol? | A set of rules that governs communication: **syntax** (format of the data), **semantics** (meaning of each field), **timing** (when and how fast to send). Example: HTTP (HyperText Transfer Protocol). |
| Simplex, half duplex, full duplex? | Simplex: one direction only (keyboard → computer). Half duplex: both directions, one at a time (walkie-talkie). Full duplex: both directions at once (phone call). |
| Point-to-point vs multipoint? | Point-to-point: a dedicated link between two devices. Multipoint: several devices share one link. |
| What is bandwidth? | In networking, the data rate of a link in bits per second; in signals, the range of frequencies a channel passes (Hz). |
| Latency? | The total time for a message to reach the destination: propagation + transmission + queuing + processing delay. |

### 1.2 Topologies and Network Types

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is a topology? | The way devices are physically or logically connected: mesh, star, bus, ring, tree, hybrid. |
| Links in a full mesh of n devices? | n(n − 1)/2 links, each device needs n − 1 ports. 10 devices → 45 links. |
| Advantage and disadvantage of star? | Easy to install and one cable failure affects only one device; but the hub/switch is a single point of failure. |
| Disadvantage of bus? | A break in the backbone stops the whole network; collisions; signal reflection without terminators. |
| How does a ring work? | Each device connects to two neighbours; a token circulates and only the holder may send. One break disables the ring (unless it is a dual ring). |
| Which topology is most used today? | Star (extended star): every PC connects to a switch. |
| LAN, MAN, WAN, PAN? | LAN (Local Area Network): a building or campus. MAN (Metropolitan Area Network): a city. WAN (Wide Area Network): country or world. PAN (Personal Area Network): about 10 m around a person (Bluetooth). |
| internet vs Internet vs Intranet? | internet: any network of networks. Internet: the global public network running TCP/IP. Intranet: a private network inside an organisation using Internet technology, not open to the public. |
| Client–server vs peer-to-peer? | Client–server: dedicated servers provide services to clients. Peer-to-peer (P2P): every computer is both client and server (e.g. BitTorrent). |

### 1.3 OSI and TCP/IP Models

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is the OSI model? | OSI (Open Systems Interconnection): a 7-layer reference model by ISO (International Organization for Standardization) describing how data moves between systems: Physical, Data link, Network, Transport, Session, Presentation, Application. |
| Why layering? | Each layer does one job and uses the services of the layer below, so layers can be designed, changed and debugged independently. |
| Job of each layer in one line? | Physical: bits on the wire. Data link: frames hop to hop, MAC addressing, error detection. Network: packets host to host, IP addressing, routing. Transport: process to process, ports, reliability. Session: dialog control, checkpoints. Presentation: translation, encryption, compression. Application: services to the user. |
| Data unit at each layer? | Application: message; Transport: segment (TCP) / datagram (UDP); Network: packet; Data link: frame; Physical: bits. |
| What is encapsulation? | Each layer adds its own header (and the data link layer a trailer) to the data from the layer above; the receiver removes them in reverse (decapsulation). |
| Layers of TCP/IP? | TCP/IP (Transmission Control Protocol / Internet Protocol): Application, Transport, Internet, Host-to-network (Network access); Forouzan uses 5: Physical, Data link, Network, Transport, Application. |
| OSI vs TCP/IP: main differences? | OSI has 7 layers, TCP/IP 4–5; OSI is a reference model made before protocols, TCP/IP was built from working protocols and is used in practice; session and presentation are merged into the application layer in TCP/IP; OSI's network layer offers both connection-oriented and connectionless service, TCP/IP's only connectionless (IP). |
| Which layer does a router, switch and hub work at? | Router: network (3). Switch and bridge: data link (2). Hub and repeater: physical (1). |
| Four types of addresses? | Physical/MAC (Media Access Control, 48-bit, data link), logical/IP (Internet Protocol, 32-bit IPv4, network), port (16-bit, transport), specific (URL, Uniform Resource Locator, or e-mail address, application). |
| Which address changes at every hop and which stays the same? | The MAC address changes at every hop; the IP address stays the same end to end (unless NAT rewrites it). |

### 1.4 Physical Layer

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Guided vs unguided media? | Guided (wired): twisted pair, coaxial cable, optical fibre. Unguided (wireless): radio waves, microwaves, infrared. |
| Why is twisted-pair cable twisted? | Twisting cancels electromagnetic interference and crosstalk between the pairs. |
| UTP vs STP? | UTP (Unshielded Twisted Pair): no shield, cheap, used in LANs. STP (Shielded Twisted Pair): metal shield, less interference, costlier. |
| Advantages of optical fibre? | Very high bandwidth, low attenuation over long distances, immune to electromagnetic interference, hard to tap. |
| Parallel vs serial transmission? | Parallel: many bits at once on many wires (fast, short distances). Serial: one bit at a time on one wire (cheaper, long distances). |
| Asynchronous vs synchronous transmission? | Asynchronous: each byte framed by a start bit (0) and stop bit(s) (1), gaps allowed. Synchronous: continuous stream in frames, no start/stop bits, faster. |
| What is line coding? | Converting a sequence of bits into a digital signal (NRZ, RZ, Manchester, AMI). |
| Data rate vs baud rate? | Data rate: bits per second. Baud (signal) rate: signal elements per second. S = c × N / r. Bandwidth depends on the baud rate. |
| What is Manchester encoding? | Every bit has a transition in the middle (deck: 0 = high → low, 1 = low → high); self-synchronizing and no DC component; used in 10 Mbps Ethernet. |
| Manchester vs Differential Manchester? | Differential Manchester always has a mid-bit transition, and the bit value is given by a transition (0) or no transition (1) at the start of the bit, so it is immune to polarity swaps; used in Token Ring. |
| Why is self-synchronization needed? | The receiver's clock must stay aligned with the sender's; transitions in the signal let it re-align, so long runs of 0s or 1s do not cause errors. |
| What is the DC component and why is it bad? | A non-zero average voltage; it cannot pass through transformers and wastes energy. |
| What is PCM? | PCM (Pulse Code Modulation) converts an analog signal to digital: sampling (at ≥ 2 × highest frequency, Nyquist), quantization, encoding. Voice: 8000 × 8 = 64 kbps. |
| Nyquist theorem? | To reconstruct a signal, sample at least twice its highest frequency: fs ≥ 2 fmax. |
| What is SONET and OC-1? | SONET (Synchronous Optical Network): standard for high-speed optical transmission. OC-1 (Optical Carrier level 1) frame = 9 × 90 bytes every 125 µs → 810 × 8 × 8000 = 51.84 Mbps; OC-n = n × 51.84 Mbps. |
| What is SDN? | SDN (Software-Defined Networking) separates the control plane (decisions, in a central controller) from the data plane (forwarding, in switches), so the network is programmed centrally (OpenFlow). |

---

## 2. Unit II – Data Link Layer: Logical Link Control

### 2.1 Role and Framing

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Main job of the data link layer? | Hop-to-hop (node-to-node) delivery of frames: framing, physical addressing, error control, flow control, access control. |
| Two sublayers of the data link layer? | LLC (Logical Link Control): framing, flow and error control. MAC (Media Access Control): who may use a shared medium, MAC addressing. |
| Three services to the network layer? | Unacknowledged connectionless (Ethernet), acknowledged connectionless (Wi-Fi), acknowledged connection-oriented (HDLC). |
| What is framing? | Wrapping each packet in a header and trailer and marking frame boundaries so the receiver can find where each frame starts and ends in the bit stream. |
| Fixed vs variable-size framing? | Fixed: the size is the delimiter (ATM, Asynchronous Transfer Mode, 53-byte cells). Variable: needs a flag at each end. |
| What is byte stuffing? | In character-oriented protocols, an ESC (escape) byte is inserted before any FLAG or ESC byte in the data so it is not mistaken for a boundary (PPP). |
| What is bit stuffing? | In bit-oriented protocols with flag 01111110, a 0 is inserted after every five consecutive 1s in the data, so six 1s never appear inside data (HDLC). |
| Why stuff a 0 even if the next bit is already 0? | So the receiver can apply one fixed rule: always delete the bit after five 1s. |

### 2.2 Error Detection and Correction

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Single-bit vs burst error? | Single-bit: only one bit changed. Burst: two or more bits changed; burst length counts from the first to the last changed bit. Burst errors are more common. |
| What is redundancy? | Extra bits sent with the data, computed from it, so the receiver can detect or correct errors. |
| Error detection vs correction? | Detection only finds that an error happened (few extra bits; then retransmit). Correction finds which bits are wrong and fixes them (many extra bits). |
| Forward error correction vs retransmission? | FEC (Forward Error Correction): the receiver corrects using redundant bits (Hamming). ARQ (Automatic Repeat reQuest): the receiver detects, the sender resends. |
| What does a parity bit detect? | Any odd number of bit errors; it misses even numbers of errors. |
| What does 2-D parity add? | Row and column parity: detects all 1-, 2- and 3-bit errors and can correct a single-bit error. |
| What is Hamming distance? | The number of positions in which two equal-length words differ (count the 1s in their XOR). |
| d_min for detection and correction? | To detect s errors, d_min = s + 1; to correct t errors, d_min = 2t + 1. |
| How does Hamming code work? | Check bits at positions 1, 2, 4, 8, …; each is the parity of the positions whose binary number contains it; at the receiver the failed checks add up to the position of the wrong bit. |
| Number of check bits for m data bits? | Smallest r with 2^r ≥ m + r + 1: 4 data bits → 3 check bits (7,4); 8 → 4 (12,8). |
| What is CRC? | CRC (Cyclic Redundancy Check): the sender appends the remainder of dividing (data + r zeros) by an agreed generator using modulo-2 division; the receiver divides the frame and accepts only if the remainder is 0. |
| Why is CRC preferred in networks? | Detects all single-bit errors, all odd numbers of errors and all bursts up to r bits, with cheap shift-register hardware. Ethernet uses CRC-32. |
| What is a checksum? | Sum of 16-bit words in one's complement, complemented; used in IP, TCP and UDP headers; weaker than CRC. |

### 2.3 Flow and Error Control Protocols

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Flow control vs error control? | Flow control stops a fast sender from overwhelming a slow receiver. Error control detects lost or damaged frames and retransmits them. |
| What is ARQ? | Automatic Repeat reQuest: lost or damaged frames are retransmitted automatically, using ACKs (acknowledgments), timers and sequence numbers. |
| How does Stop-and-Wait ARQ work? | Send one frame, keep a copy, start a timer; wait for its ACK; resend on time-out. Sequence numbers are 0 and 1. |
| Why are sequence numbers needed in Stop-and-Wait ARQ? | If an ACK is lost, the sender resends a frame the receiver already has; the sequence number lets the receiver detect and discard the duplicate. |
| Drawback of Stop-and-Wait? | The link is idle while waiting for each ACK; efficiency U = 1/(1 + 2a), very low on long or fast links. |
| What is a sliding window? | The sender may have several frames (up to the window size) sent but not yet acknowledged; the window slides forward as ACKs arrive. |
| Go-Back-N vs Selective Repeat? | Go-Back-N: receiver window 1, out-of-order frames discarded, on loss the lost frame and all after it are resent; send window ≤ 2^m − 1. Selective Repeat: receiver buffers out-of-order frames, only the lost frame is resent, uses NAK (negative acknowledgment); windows ≤ 2^(m−1). |
| Why must the Go-Back-N window be less than 2^m? | With a window of 2^m, if all ACKs are lost the receiver would accept an old resent frame as a new one with the same number. |
| What is piggybacking? | Sending the ACK for received frames inside a data frame going the other way, saving separate ACK frames. |
| What is the bandwidth-delay product? | BDP = bandwidth × delay: the number of bits that can be in transit on the link; the window must be at least this large to keep the link busy. |

### 2.4 HDLC and PPP

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is HDLC? | HDLC (High-level Data Link Control): a bit-oriented protocol (flag 01111110, bit stuffing) for point-to-point and multipoint links that implements ARQ. |
| HDLC transfer modes? | NRM (Normal Response Mode): a primary station polls secondaries. ABM (Asynchronous Balanced Mode): two combined stations, either can send at any time. |
| HDLC frame types? | I-frames (Information: data + piggybacked ACK), S-frames (Supervisory: RR, RNR, REJ, SREJ), U-frames (Unnumbered: link setup and teardown). |
| What is PPP? | PPP (Point-to-Point Protocol): a byte-oriented protocol for point-to-point links between a user and an ISP (Internet Service Provider); provides framing, authentication and IP address configuration. |
| PPP frame format? | Flag (01111110) \| Address (11111111) \| Control (00000011) \| Protocol \| Payload (≤ 1500 bytes) \| FCS (Frame Check Sequence) \| Flag. |
| What does PPP not provide? | No flow control, no retransmission (only CRC error detection), no multipoint addressing. |
| PPP phases? | Dead → Establish → Authenticate → Network → Open → Terminate → Dead. |
| Three sub-protocols of PPP? | LCP (Link Control Protocol): sets up, tests, terminates the link. AP (Authentication Protocols): PAP and CHAP. NCP (Network Control Protocol), e.g. IPCP (IP Control Protocol): configures IP and assigns an address. |
| PAP vs CHAP? | PAP (Password Authentication Protocol): 2 steps, password sent in plain text. CHAP (Challenge Handshake Authentication Protocol): 3 steps, the server sends a random challenge and the user returns a value computed from it and the password, so the password is never sent. |
| Is PPP used in LANs? | No, it is point-to-point only; LANs use Ethernet or Wi-Fi. It reaches Ethernet only as PPPoE (PPP over Ethernet) for ISP logins on DSL and fibre. |
| Why is PPP more popular than HDLC? | PPP adds authentication, IP address assignment, a protocol field for many network-layer protocols, and link negotiation, which ISPs need. |

---

## 3. Unit III – Medium Access Control Sublayer

### 3.1 Random Access

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Why is the MAC sublayer needed? | On a shared (multiaccess) channel simultaneous transmissions collide; MAC decides who may transmit and handles MAC addressing. |
| Static vs dynamic channel allocation? | Static: the channel is divided in advance, e.g. FDM (Frequency Division Multiplexing), wasteful for bursty traffic. Dynamic: stations share the whole channel on demand using multiple-access protocols. |
| What is a collision? | Two stations transmit on a shared channel at the same time; the signals overlap and both frames are garbled. |
| What is ALOHA? | A random access protocol where a station sends whenever it has data, without listening; if no ACK arrives it waits a random time and resends. |
| Pure vs Slotted ALOHA? | Pure: send any time, vulnerable time 2 × Tfr, max throughput 18.4% (G = 0.5). Slotted: send only at slot starts, vulnerable time Tfr, max 36.8% (G = 1). |
| What is vulnerable time? | The period during which another transmission starting would collide with a given frame. |
| What is CSMA? | CSMA (Carrier Sense Multiple Access): listen before talking; send only if the channel is idle. Vulnerable time is the propagation time Tp. |
| Why do collisions still happen in CSMA? | Propagation delay: a station may sense the channel idle because another station's signal has not reached it yet. |
| 1-persistent, non-persistent, p-persistent? | 1-persistent: keep sensing, send the moment the line is idle (most collisions; Ethernet). Non-persistent: if busy, wait a random time before sensing again (fewer collisions, idle time). p-persistent: when idle, send with probability p, else wait one slot (balance). |
| What is CSMA/CD? | CSMA with Collision Detection: the station listens while sending, aborts on a collision, sends a jam signal, waits a random backoff and retries. Used in half-duplex wired Ethernet. |
| What is the jam signal? | A short 32-bit signal sent after detecting a collision so every station knows a collision occurred. |
| What is binary exponential backoff? | After the k-th collision, choose R randomly from 0 to 2^k − 1 and wait R slot times; the range doubles with each collision so retries spread out; give up after 16 attempts. |
| Why is there a minimum frame size in Ethernet? | For CSMA/CD the sender must still be transmitting when news of a collision returns, so Tfr ≥ 2 × Tp; at 10 Mbps and 2500 m this gives 512 bits = 64 bytes. |
| Formula for minimum frame size? | Lmin = 2 × Tp × R = 2dR / v. |
| Why did the minimum frame stay 64 bytes at higher speeds? | The cable length was reduced as speed rose, and backward compatibility required the same frame format; at Gigabit and above links are full duplex with no collisions. |
| Is CSMA/CD used today? | Hardly: switched full-duplex Ethernet has no collisions, so CSMA/CD is not needed; 10 Gbps Ethernet does not support half duplex at all. |
| What is CSMA/CA? | CSMA with Collision Avoidance (Wi-Fi): wait an IFS (interframe space), then a random backoff, optionally reserve the channel with RTS/CTS, and confirm success with an ACK. |
| Why can't Wi-Fi use CSMA/CD? | A radio cannot hear others while transmitting (its own signal is too strong), fading hides collisions, and hidden stations collide at the receiver where the sender cannot sense it. |
| What is the hidden station problem? | Two stations out of each other's range both send to a station between them and collide there without knowing. RTS (Request To Send) / CTS (Clear To Send) solves it: the CTS is heard by everyone near the receiver. |
| What is NAV? | NAV (Network Allocation Vector): a timer set from the duration field in RTS/CTS; stations stay silent until it expires (virtual carrier sensing). |
| What is the exposed station problem? | A station stays silent because it hears a nearby sender, even though its own transmission would not interfere with the receiver; wastes the channel. |

### 3.2 Ethernet and Wireless LANs

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is Ethernet? | The IEEE (Institute of Electrical and Electronics Engineers) 802.3 wired LAN standard; connectionless and unreliable (no ACKs). |
| Ethernet frame fields? | Preamble (7 B), SFD (Start Frame Delimiter, 1 B), destination (6 B), source (6 B), length/type (2 B), data 46–1500 B, CRC (4 B). Frame: 64 to 1518 bytes. |
| What is a MAC address? | A 48-bit hardware address burnt into the NIC (Network Interface Card), written in hex (e.g. 4A:30:10:21:10:1A); first 3 bytes identify the manufacturer (OUI, Organizationally Unique Identifier). |
| Unicast, multicast, broadcast MAC? | Second hex digit even → unicast, odd → multicast; FF:FF:FF:FF:FF:FF → broadcast. |
| Hub vs switch? | A hub repeats every signal to all ports (one collision domain, layer 1). A switch learns MAC addresses and forwards each frame only to the destination port (each port its own collision domain, layer 2). |
| Collision domain vs broadcast domain? | Collision domain: where frames can collide (split by switches). Broadcast domain: where a broadcast reaches (split by routers or VLANs). |
| Ethernet generations? | Standard 10 Mbps (802.3), Fast 100 Mbps (802.3u), Gigabit 1 Gbps (802.3z), 10 Gigabit (802.3ae); all keep the same frame format. |
| What does 10Base-T mean? | 10 Mbps, baseband signalling, twisted-pair cable (100 m). |
| BSS vs ESS? | BSS (Basic Service Set): stations with an optional AP (Access Point); without an AP it is an ad hoc network. ESS (Extended Service Set): several BSSs connected by a distribution system (wired LAN). |
| DCF vs PCF? | DCF (Distributed Coordination Function): CSMA/CA, mandatory. PCF (Point Coordination Function): optional, the AP polls stations, contention-free. |
| SIFS, PIFS, DIFS? | Interframe spaces: SIFS (Short IFS) for ACK and CTS, PIFS (PCF IFS) for the AP's polling, DIFS (DCF IFS) before a new frame; shorter IFS = higher priority. |
| Wi-Fi 4, 5, 6? | Wi-Fi 4 = 802.11n (2.4 + 5 GHz, MIMO, 600 Mbps). Wi-Fi 5 = 802.11ac (5 GHz, 256-QAM, downlink MU-MIMO, ≈ 6.9 Gbps). Wi-Fi 6 = 802.11ax (OFDMA, 1024-QAM, uplink + downlink MU-MIMO, TWT, 9.6 Gbps). |
| What is MIMO? | MIMO (Multiple Input Multiple Output): several antennas send several data streams at once on the same channel. |
| What is OFDMA? | OFDMA (Orthogonal Frequency Division Multiple Access): the channel's subcarriers are split among several users in one transmission (Wi-Fi 6). |
| What is Bluetooth? | A short-range wireless PAN standard (IEEE 802.15.1) in the 2.4 GHz band; a piconet has one primary and up to 7 active secondaries. |

---

## 4. Unit IV – Network Layer

### 4.1 Switching and Addressing

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Job of the network layer? | Host-to-host delivery across networks: logical (IP) addressing, routing, forwarding, fragmentation. |
| Routing vs forwarding? | Routing builds the routing table (decides paths, using routing protocols). Forwarding moves each arriving packet to the right output port using that table. |
| Circuit vs packet switching? | Circuit switching: a dedicated path is set up first and reserved (telephone). Packet switching: data is split into packets that share links, no reservation (Internet). |
| Datagram vs virtual-circuit network? | Datagram: each packet carries the full address and is routed independently, no setup (IP). Virtual circuit: a path is set up first, packets carry a short VC number and follow it (ATM, Frame Relay). |
| Why are QoS and congestion control hard in a datagram network? | Routers keep no per-flow state, there is no setup at which to reserve resources or refuse a flow, and packets may take different paths, so delay varies. |
| What is an IPv4 address? | IPv4 (Internet Protocol version 4): a 32-bit logical address in dotted decimal (192.168.1.10), with a network part and a host part. |
| IPv4 classes? | A: 0–127 (/8). B: 128–191 (/16). C: 192–223 (/24). D: 224–239 multicast. E: 240–255 reserved. |
| Why was classful addressing abandoned? | Fixed block sizes wasted addresses (a class B has 65,534 hosts, a class C only 254) and exhausted the address space. |
| What is a subnet mask? | A 32-bit pattern with 1s for the network (and subnet) bits; address AND mask = network address. |
| What is subnetting? | Borrowing host bits to split one network into smaller subnets; s borrowed bits → 2^s subnets, each with 2^h − 2 usable hosts. |
| Why subtract 2 from the number of hosts? | The all-0s host address is the network address and the all-1s is the broadcast address. |
| What is CIDR? | CIDR (Classless Inter-Domain Routing): any prefix length (a.b.c.d/n), blocks of 2^(32−n) addresses, no classes. |
| What is VLSM? | VLSM (Variable-Length Subnet Masking): subnets of different sizes in one network, allocating the largest first, to reduce waste. |
| What is supernetting? | Combining contiguous blocks into one larger block with a shorter prefix, so one routing entry covers them (route aggregation). |
| Private IP ranges? | 10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16; not routed on the Internet. |
| What is NAT? | NAT (Network Address Translation): a router replaces private source addresses (and ports) with its public address and keeps a table to send replies back; lets many hosts share one public IP. |
| Loopback address? | 127.0.0.1 (127.0.0.0/8): traffic to it never leaves the host; used to test the TCP/IP stack. |
| What is a default gateway? | The router a host sends packets to when the destination is not on its own network. |

### 4.2 IP, IPv6, ICMP, ARP

| Question | Answer |
|----------------------|----------------------------------------------------------|
| IPv4 header size? | 20 bytes without options, up to 60 bytes with options. |
| Important IPv4 header fields? | Version, HLEN (header length), service type, total length, identification, flags, fragment offset, TTL, protocol, header checksum, source and destination addresses. |
| What is TTL? | TTL (Time To Live): decremented by every router; at 0 the packet is discarded and ICMP "time exceeded" is sent back, so packets cannot loop forever. |
| What does the protocol field say? | Which upper-layer protocol is inside: 1 ICMP, 6 TCP, 17 UDP. |
| What is fragmentation? | Splitting a datagram larger than a link's MTU (Maximum Transmission Unit) into smaller fragments; data in multiples of 8 bytes; offset in 8-byte units; only the destination reassembles. |
| Why do we need IPv6? | IPv4's 4.3 billion addresses ran out; IPv6 (Internet Protocol version 6) has 128-bit addresses, a simpler fixed 40-byte header, no router fragmentation, no checksum, built-in autoconfiguration and security. |
| IPv6 address notation? | 8 groups of 4 hex digits separated by colons; leading zeros may be dropped and one run of zero groups written as ::. |
| IPv4 to IPv6 transition methods? | Dual stack (both protocols on a host), tunneling (IPv6 inside IPv4), header translation. |
| What is ICMP? | ICMP (Internet Control Message Protocol): reports errors (destination unreachable, time exceeded, parameter problem, redirect) and answers queries (echo request/reply) for IP. |
| How does ping work? | It sends ICMP echo requests and measures the time until echo replies return. |
| How does traceroute work? | It sends packets with TTL = 1, 2, 3, …; each router where TTL reaches 0 returns ICMP time exceeded, revealing the path hop by hop. |
| What is ARP? | ARP (Address Resolution Protocol): finds the MAC address for a known IP on the same network; the request is broadcast, the reply unicast, and results are cached. |
| What is RARP? | Reverse ARP: MAC → IP; replaced by DHCP. |
| ARP for a destination on another network? | The host ARPs for its default gateway's MAC, not the destination's. |

### 4.3 Routing and Congestion

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Static vs dynamic routing? | Static: routes configured by hand. Dynamic: routers exchange information and update tables automatically (RIP, OSPF, BGP). |
| What is an autonomous system? | AS (Autonomous System): a group of networks under one administration (e.g. one ISP). Interior protocols run inside, exterior protocols (BGP) between ASs. |
| Distance vector routing? | Each router periodically sends its whole table to its neighbours; new cost = link cost + neighbour's cost, keep the minimum (Bellman-Ford). Example: RIP. |
| Count-to-infinity problem? | After a link failure, DV routers keep increasing each other's costs slowly because each believes the other still has a route; fixed by split horizon, poison reverse and a maximum hop count. |
| What is RIP? | RIP (Routing Information Protocol): DV protocol, metric = hop count, maximum 15 hops (16 = unreachable), updates every 30 s over UDP port 520. |
| Link state routing? | Each router floods its link costs (LSP, Link State Packet) to all routers, builds the full topology, and runs Dijkstra's algorithm. Example: OSPF. |
| What is OSPF? | OSPF (Open Shortest Path First): link-state protocol, divides an AS into areas with backbone area 0, fast convergence. |
| DV vs LS? | DV: knows only neighbours' distances, shares the whole table with neighbours, slow convergence, count-to-infinity. LS: knows the whole topology, floods its own links to all, fast convergence, more memory and computation. |
| What is BGP? | BGP (Border Gateway Protocol): path-vector routing between ASs; advertises the full list of ASs on each path (prevents loops) and applies policies; runs over TCP port 179. |
| What is congestion? | Load exceeds network capacity, so router queues fill, delay grows and packets are dropped. |
| Open-loop vs closed-loop congestion control? | Open loop prevents congestion (retransmission, window, discard and admission policies). Closed loop removes it after it starts (backpressure, choke packets, implicit and explicit signalling). |
| Leaky bucket vs token bucket? | Leaky bucket: sends at a constant rate, drops packets when full. Token bucket: tokens accumulate at rate ρ up to capacity C, so an idle host can later send a burst; tokens (not packets) are dropped when full. |
| What is QoS? | QoS (Quality of Service): guarantees a flow needs for reliability, delay, jitter (variation in delay) and bandwidth; provided by scheduling, traffic shaping, reservation (IntServ with RSVP) or classes (DiffServ). |
| What is MPLS? | MPLS (Multi-Protocol Label Switching): routers forward by a short label instead of the IP address, like a virtual circuit inside an IP network; fast forwarding and traffic engineering. |

---

## 5. Unit V – Transport Layer

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Job of the transport layer? | Process-to-process delivery using port numbers, plus (in TCP) reliability, flow control and congestion control. |
| What is a port number? | A 16-bit number identifying a process: well-known 0–1023, registered 1024–49,151, ephemeral 49,152–65,535. |
| What is a socket? | An endpoint of communication identified by IP address + port number; a connection is the pair of client and server sockets. |
| Multiplexing and demultiplexing? | Multiplexing: many processes send through one transport protocol, which adds ports. Demultiplexing: the receiver uses the destination port to hand each segment to the right process. |
| TCP vs UDP? | TCP (Transmission Control Protocol): connection-oriented, reliable, ordered byte stream, flow and congestion control, 20–60-byte header. UDP (User Datagram Protocol): connectionless, unreliable, message-oriented, no flow control, 8-byte header, faster. |
| Applications using TCP and UDP? | TCP: HTTP, FTP, SMTP, SSH. UDP: DNS, DHCP, SNMP, VoIP (Voice over IP), live video, online games. |
| UDP header fields? | Source port, destination port, length, checksum (8 bytes in total). |
| How can UDP work without flow and error control? | It is used where speed matters more than reliability (real-time media) or where the application handles loss itself (DNS retries after a timeout); a corrupted datagram is silently discarded. |
| What is the pseudo-header? | Source IP, destination IP, protocol and length, included in the UDP/TCP checksum calculation so a segment delivered to the wrong host is detected. |
| Main TCP header fields? | Ports, sequence number, acknowledgment number, HLEN, flags (URG, ACK, PSH, RST, SYN, FIN), window size, checksum, urgent pointer, options. |
| What do the TCP flags mean? | URG urgent data, ACK acknowledgment valid, PSH push to the application now, RST reset the connection, SYN synchronize sequence numbers (setup), FIN finish (release). |
| What is the sequence number? | The number of the first data byte in the segment; TCP numbers bytes, not segments. |
| What is the acknowledgment number? | The number of the next byte expected; cumulative (acknowledges everything before it). |
| Explain the three-way handshake. | Client sends SYN (seq = x); server replies SYN + ACK (seq = y, ack = x + 1); client sends ACK (ack = y + 1). Both sides now know each other's initial sequence numbers. |
| Why three-way and not two-way? | So the server knows the client received its sequence number, and so an old duplicate SYN cannot open a false connection (the client rejects it with RST). |
| How is a TCP connection closed? | Each direction is closed separately: FIN, ACK from one side, then FIN, ACK from the other (often three segments); the side that closed first waits in TIME-WAIT. |
| What is half-close? | One side has finished sending (sent FIN) but can still receive data from the other side. |
| What is flow control in TCP? | The receiver advertises its free buffer space as the window (rwnd, receiver window); the sender keeps no more than that many unacknowledged bytes. |
| Four TCP timers? | Retransmission (resend if no ACK), persistence (probe a zero window to avoid deadlock), keepalive (check an idle connection, after 2 hours), TIME-WAIT (wait 2 × MSL, Maximum Segment Lifetime, before closing). |
| How is the retransmission timeout set? | From smoothed RTT (Round-Trip Time) measurements: RTO = SRTT + 4 × RTTVAR; Karn's algorithm ignores RTTs of retransmitted segments and doubles the RTO after a retransmission. |
| What is fast retransmit? | On three duplicate ACKs the sender resends the missing segment immediately, without waiting for the timer. |
| How does TCP congestion control work? | Slow start (cwnd, congestion window, doubles every RTT up to ssthresh), congestion avoidance (+1 MSS per RTT), and on loss ssthresh = cwnd/2 with cwnd reset to 1 (timeout) or to ssthresh (three duplicate ACKs). |
| Flow control vs congestion control? | Flow control protects the receiver (rwnd); congestion control protects the network (cwnd). The sender uses min(rwnd, cwnd). |
| What is MSS? | MSS (Maximum Segment Size): the largest data a TCP segment carries, agreed in the SYN options (typically 1460 bytes on Ethernet). |

---

## 6. Unit VI – Application Layer

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What does the application layer do? | Provides services to users' programs; each application protocol defines the messages client and server exchange (HTTP, DNS, SMTP, FTP, DHCP). |
| What is DNS? | DNS (Domain Name System): a distributed, hierarchical database that maps host names to IP addresses. |
| DNS hierarchy? | Root servers → TLD (Top-Level Domain) servers (.com, .edu, .in) → authoritative servers for each domain; local DNS servers query them and cache answers. |
| Recursive vs iterative query? | Recursive: the server asked returns the final answer. Iterative: each server returns a referral and the asker contacts the next server itself. Host → local server is recursive; local server → others iterative. |
| Common DNS records? | A (name → IPv4), AAAA (→ IPv6), NS (name server), CNAME (alias), MX (mail server), PTR (IP → name). |
| Why does DNS use UDP? | Queries and replies are small and fit in one datagram, no handshake is needed (one round trip), and servers keep no per-client state. Lost queries are retried by the resolver; TCP is used for large replies and zone transfers. |
| DNS port? | 53 (UDP and TCP). |
| What is HTTP? | HTTP (HyperText Transfer Protocol): request–response protocol for the web over TCP port 80 (HTTPS, HTTP Secure, on 443, encrypted with TLS). |
| Why is HTTP called stateless? | The server keeps no memory of earlier requests; cookies are used to remember users. |
| Common HTTP methods? | GET (fetch), POST (send data), PUT (upload), DELETE, HEAD (headers only). |
| Common status codes? | 200 OK, 301 Moved Permanently, 304 Not Modified, 404 Not Found, 500 Internal Server Error. |
| Persistent vs non-persistent HTTP? | Non-persistent (HTTP/1.0): a new TCP connection per object, 2 RTT each. Persistent (HTTP/1.1): one connection reused for all objects, so the handshake is paid once; pipelining sends requests without waiting. |
| What is a cookie? | A small piece of data a server asks the browser to store and send back with later requests, used for logins and shopping carts. |
| What is a proxy server? | A server that makes requests on behalf of clients; caches pages, filters content and hides internal addresses. |
| How does e-mail work? | The sender's user agent sends to its mail server with SMTP; that server sends to the recipient's mail server with SMTP (found by DNS MX lookup); the recipient retrieves it with POP3 or IMAP. |
| SMTP, POP3, IMAP and ports? | SMTP (Simple Mail Transfer Protocol, 25): push mail. POP3 (Post Office Protocol 3, 110): download and usually delete. IMAP (Internet Message Access Protocol, 143): keep mail on the server, sync across devices. |
| POP3 vs IMAP? | POP3 downloads mail to one device and removes it from the server; IMAP keeps it on the server with folders and search, so all devices see the same mailbox. |
| What is MIME? | MIME (Multipurpose Internet Mail Extensions): lets SMTP, which carries only 7-bit ASCII, send attachments and non-English text by encoding them (base64, quoted-printable) and labelling them (Content-Type). |
| What is DHCP? | DHCP (Dynamic Host Configuration Protocol): automatically gives a host its IP address, subnet mask, default gateway and DNS server, for a lease time; UDP ports 67 (server) and 68 (client). |
| DHCP steps? | DORA: Discover (broadcast), Offer, Request (broadcast), Acknowledge. |
| Why is DHCP Request broadcast? | So other DHCP servers that made offers know they were not chosen and can release their offered addresses. |
| What is a DHCP relay agent? | A router that forwards DHCP broadcasts to a DHCP server on another network. |
| What is FTP and its ports? | FTP (File Transfer Protocol): transfers files over TCP using a control connection on port 21 (commands, kept open) and a data connection on port 20 (opened per file). |
| Why does FTP use two connections? | So commands can be sent during a transfer and the control channel stays responsive, and closing the data connection marks the end of each file. |
| Active vs passive FTP? | Active: the server opens the data connection to the client. Passive: the client opens it to a port the server announces (works through firewalls and NAT). |
| What is SNMP? | SNMP (Simple Network Management Protocol): a manager reads and sets variables (MIB, Management Information Base) on agents in network devices; agents send traps for events; UDP ports 161 and 162. |
| Telnet vs SSH? | Both give remote login; Telnet (port 23) sends everything in plain text, SSH (Secure Shell, port 22) encrypts the session. |
| What happens when you type a URL in a browser? | DHCP has already given the PC an address and DNS server; the browser resolves the name with DNS, opens a TCP connection (three-way handshake, TLS for HTTPS) to port 80/443, sends an HTTP GET, receives the page and then fetches its objects. |

---

## 7. Lab and Practical Questions

> [!note] These are the questions most CN labs ask: network commands, Packet Tracer, Wireshark, socket programming and cabling. Check them against the experiments your lab actually did.

### 7.1 Network Commands

| Command | What it does |
|----------------------|----------------------------------------------------------|
| `ipconfig` / `ipconfig /all` (Windows), `ifconfig` / `ip a` (Linux) | Shows the host's IP address, mask, default gateway, MAC address, DNS servers and DHCP lease. |
| `ipconfig /release`, `/renew` | Gives back and requests again a DHCP address. |
| `ipconfig /flushdns` | Clears the local DNS cache. |
| `ping <host>` | Tests reachability and round-trip time with ICMP echo request/reply. |
| `tracert <host>` (Windows), `traceroute` (Linux) | Lists the routers on the path using increasing TTL and ICMP time-exceeded replies. |
| `nslookup <name>` | Queries DNS for a name's IP address (or records). |
| `netstat -an` | Shows active connections and listening ports with their states (ESTABLISHED, LISTEN, TIME_WAIT). |
| `arp -a` | Shows the ARP cache (IP-to-MAC mappings). |
| `route print` / `ip route` | Shows the host's routing table. |
| `hostname`, `getmac` | Shows the computer's name and its MAC addresses. |
| `pathping` | Combines ping and tracert, with loss statistics per hop. |

### 7.2 Cisco Packet Tracer

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is Packet Tracer? | Cisco's network simulator for building topologies with routers, switches and PCs, configuring them and watching packets flow (simulation mode). |
| Straight-through vs crossover cable? | Straight-through connects different device types (PC–switch, switch–router). Crossover connects similar devices (PC–PC, switch–switch, router–router, PC–router directly). Modern ports auto-detect (Auto-MDIX). |
| Which cable connects a PC to a router's console? | A console (rollover) cable, used to configure the router through a terminal program. |
| Router CLI modes? | User EXEC (`Router>`), privileged EXEC (`Router#`, via `enable`), global configuration (`Router(config)#`, via `configure terminal`), interface configuration (`Router(config-if)#`). |
| Configure a router interface? | `interface gig0/0` → `ip address 192.168.1.1 255.255.255.0` → `no shutdown` (router interfaces are shut down by default). |
| Add a static route? | `ip route <destination network> <mask> <next-hop IP>`, e.g. `ip route 10.0.2.0 255.255.255.0 192.168.1.2`. |
| Configure RIP? | `router rip` → `version 2` → `network <each directly connected network>`. |
| Configure OSPF? | `router ospf 1` → `network <network> <wildcard mask> area 0`. |
| Configure a DHCP server on a router? | `ip dhcp pool LAB` → `network 192.168.1.0 255.255.255.0` → `default-router 192.168.1.1` → `dns-server 8.8.8.8`; optionally `ip dhcp excluded-address`. |
| Create a VLAN on a switch? | `vlan 10` → `name SALES`; on the port: `switchport mode access` → `switchport access vlan 10`; between switches: `switchport mode trunk`. |
| What is a VLAN? | VLAN (Virtual LAN): switch ports grouped into separate broadcast domains by configuration, regardless of location; trunk links carry many VLANs, tagged with IEEE 802.1Q. |
| Useful show commands? | `show ip route`, `show running-config`, `show ip interface brief`, `show vlan brief`, `show mac-address-table`. |
| Save the configuration? | `copy running-config startup-config` (or `write memory`). |

### 7.3 Wireshark

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is Wireshark? | A packet analyser that captures frames on an interface and decodes every header layer by layer. |
| Capture filter vs display filter? | A capture filter decides what is recorded (BPF syntax: `host 10.0.0.1`, `port 80`). A display filter only hides packets already captured (`ip.addr == 10.0.0.1`, `tcp.port == 80`). |
| Common display filters? | `http`, `dns`, `arp`, `icmp`, `tcp`, `udp`, `ip.addr == x`, `tcp.port == 443`, `tcp.flags.syn == 1 && tcp.flags.ack == 0` (only connection requests). |
| How do you see the three-way handshake? | Filter `tcp.port == 80`, open a site, and find SYN, SYN-ACK, ACK with sequence and acknowledgment numbers (Wireshark shows relative numbers starting at 0). |
| What does "Follow TCP Stream" do? | Reassembles and shows the whole conversation of one TCP connection, e.g. the full HTTP request and response. |
| What is promiscuous mode? | The NIC passes all frames it sees to the capture program, not just those addressed to it. |

```{=latex}
\newpage
```

### 7.4 Socket Programming

| Question | Answer |
|----------------------|----------------------------------------------------------|
| What is a socket in programming? | An API (Application Programming Interface) endpoint through which a program sends and receives data over the network. |
| TCP server calls in order? | `socket()` → `bind()` → `listen()` → `accept()` → `recv()` / `send()` → `close()`. |
| TCP client calls in order? | `socket()` → `connect()` → `send()` / `recv()` → `close()`. |
| UDP server and client calls? | Server: `socket(SOCK_DGRAM)` → `bind()` → `recvfrom()` / `sendto()`. Client: `socket()` → `sendto()` / `recvfrom()`. No `listen`, `accept` or `connect`. |
| SOCK_STREAM vs SOCK_DGRAM? | SOCK_STREAM = TCP (connection, byte stream); SOCK_DGRAM = UDP (datagrams). AF_INET = IPv4 address family. |
| What does `bind()` do? | Attaches the socket to a local IP address and port so clients can reach it. |
| What does `accept()` return? | A new socket for that one client connection; the listening socket keeps waiting for others. |
| What is htons()? | Host-to-network short: converts a 16-bit port number to network byte order (big-endian). |

```python
"""TCP echo server (Python): run it, then connect with the client below"""
import socket
srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
srv.bind(("0.0.0.0", 5000)); srv.listen(1)
conn, addr = srv.accept()                    # three-way handshake completes here
conn.sendall(conn.recv(1024).upper()); conn.close(); srv.close()

"""TCP client"""
cli = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
cli.connect(("127.0.0.1", 5000)); cli.sendall(b"hello")
print(cli.recv(1024)); cli.close()           # prints b'HELLO'
```

### 7.5 Cabling and Lab Programs

| Question | Answer |
|----------------------|----------------------------------------------------------|
| Connector on Ethernet cable? | RJ-45 (Registered Jack 45), 8 pins. |
| T568B colour order? | White-orange, orange, white-green, blue, white-blue, green, white-brown, brown. T568A swaps the orange and green pairs. |
| Straight-through and crossover wiring? | Straight-through: same standard (T568B) at both ends. Crossover: T568A at one end, T568B at the other. |
| Cable categories? | Cat 5e: 1 Gbps, 100 m. Cat 6: 1 Gbps (10 Gbps up to 55 m). Cat 6a: 10 Gbps, 100 m. |
| Tool used to fix the connector? | A crimping tool; a LAN tester checks the wiring. |
| How does your CRC program work? | Append r zeros to the data, XOR the generator wherever the leading bit is 1 (modulo-2 division), take the r-bit remainder and append it; the receiver divides again and checks for a zero remainder. |
| How does your Hamming code program work? | Place data bits at non-power-of-2 positions, compute each check bit as the even parity of its positions; at the receiver recompute the checks, and the failed check positions add up to the error position, which is flipped. |
| How does your subnetting program work? | Read the address and prefix, build the mask, AND for the network address, OR with the inverted mask for the broadcast address, and list the subnet ranges by stepping through the block size. |

---

## 8. Quick Differences (One Line Each)

| Pair | Difference |
|----------------------|----------------------------------------------------------|
| Hub vs switch vs router | Hub repeats to all ports (layer 1); switch forwards by MAC address (layer 2); router forwards by IP address between networks (layer 3). |
| MAC vs IP address | MAC: 48-bit, hardware, changes every hop, local delivery. IP: 32/128-bit, logical, end to end, routing. |
| TCP vs UDP | Reliable connection-oriented stream vs fast connectionless datagrams. |
| IPv4 vs IPv6 | 32-bit vs 128-bit addresses; 20–60-byte vs fixed 40-byte header; checksum vs none; router fragmentation vs source only; broadcast vs multicast/anycast. |
| Flow vs congestion control | Protects the receiver vs protects the network. |
| Static vs dynamic routing | Manual routes vs routes learned from routing protocols. |
| DV vs link state | Neighbours' tables, Bellman-Ford, slow vs full map, Dijkstra, fast. |
| CSMA/CD vs CSMA/CA | Detect collisions on wired Ethernet vs avoid them on Wi-Fi with IFS, backoff, RTS/CTS and ACKs. |
| Pure vs Slotted ALOHA | Send any time (18.4%) vs send at slot starts (36.8%). |
| Go-Back-N vs Selective Repeat | Resend everything after the loss vs resend only the lost frame. |
| Byte vs bit stuffing | ESC byte before FLAG/ESC (PPP) vs 0 after five 1s (HDLC). |
| HDLC vs PPP | Bit-oriented with ARQ, multipoint vs byte-oriented, point-to-point, authentication and IP assignment, no ARQ. |
| POP3 vs IMAP | Download and delete vs keep and sync on the server. |
| HTTP vs HTTPS | Plain text on port 80 vs encrypted with TLS (Transport Layer Security) on port 443. |
| Persistent vs non-persistent HTTP | One reused connection vs one connection per object. |
| Circuit vs packet switching | Dedicated reserved path vs shared links, packets routed independently. |
| Datagram vs virtual circuit | No setup, full address per packet vs setup, VC number, fixed path. |
| Leaky vs token bucket | Constant output, drops packets vs allows bursts, drops tokens. |
| Subnetting vs supernetting | Split one network into smaller ones vs combine contiguous networks into one route. |
| Collision vs broadcast domain | Split by switches vs split by routers and VLANs. |
| Error detection vs correction | Find that an error exists vs find and fix the wrong bits. |
| LAN vs WAN | Small area, high speed, privately owned vs large area, slower, leased or public links. |

---

## 9. Abbreviations

| Abbreviation | Full form |
|---|---|
| ABM / NRM | Asynchronous Balanced Mode / Normal Response Mode |
| ACK / NAK | Acknowledgment / Negative Acknowledgment |
| AMI | Alternate Mark Inversion |
| AP | Access Point (Wi-Fi) / Authentication Protocol (PPP) |
| API | Application Programming Interface |
| ARP / RARP | Address Resolution Protocol / Reverse ARP |
| ARQ | Automatic Repeat reQuest |
| AS | Autonomous System |
| ATM | Asynchronous Transfer Mode |
| BDP | Bandwidth-Delay Product |
| BGP | Border Gateway Protocol |
| BSS / ESS | Basic Service Set / Extended Service Set |
| CHAP / PAP | Challenge Handshake / Password Authentication Protocol |
| CIDR | Classless Inter-Domain Routing |
| CRC / FCS | Cyclic Redundancy Check / Frame Check Sequence |
| CSMA/CD, CSMA/CA | Carrier Sense Multiple Access with Collision Detection / Collision Avoidance |
| CTS / RTS | Clear To Send / Request To Send |
| cwnd / rwnd | Congestion window / Receiver window |
| DCF / PCF | Distributed / Point Coordination Function |
| DHCP | Dynamic Host Configuration Protocol |
| DIFS / PIFS / SIFS | DCF / PCF / Short Interframe Space |
| DNS | Domain Name System |
| DV / LS | Distance Vector / Link State |
| FDM | Frequency Division Multiplexing |
| FEC | Forward Error Correction |
| FTP | File Transfer Protocol |
| HDLC | High-level Data Link Control |
| HTTP / HTTPS | HyperText Transfer Protocol (Secure) |
| ICMP | Internet Control Message Protocol |
| IEEE | Institute of Electrical and Electronics Engineers |
| IFS | Interframe Space |
| IMAP | Internet Message Access Protocol |
| IP | Internet Protocol |
| IPCP | Internet Protocol Control Protocol |
| ISO | International Organization for Standardization |
| ISP | Internet Service Provider |
| LAN / MAN / WAN / PAN | Local / Metropolitan / Wide / Personal Area Network |
| LCP / NCP | Link Control Protocol / Network Control Protocol |
| LLC / MAC | Logical Link Control / Media Access Control |
| LSP | Link State Packet |
| MIB | Management Information Base |
| MIME | Multipurpose Internet Mail Extensions |
| MIMO | Multiple Input Multiple Output |
| MPLS | Multi-Protocol Label Switching |
| MSL / MSS | Maximum Segment Lifetime / Maximum Segment Size |
| MTU | Maximum Transmission Unit |
| NAT | Network Address Translation |
| NAV | Network Allocation Vector |
| NIC | Network Interface Card |
| NRZ / RZ | Non-Return-to-Zero / Return-to-Zero |
| OC | Optical Carrier |
| OFDMA | Orthogonal Frequency Division Multiple Access |
| OSI | Open Systems Interconnection |
| OSPF | Open Shortest Path First |
| OUI | Organizationally Unique Identifier |
| P2P | Peer-to-Peer |
| PCM | Pulse Code Modulation |
| POP3 | Post Office Protocol version 3 |
| PPP / PPPoE | Point-to-Point Protocol / PPP over Ethernet |
| QAM | Quadrature Amplitude Modulation |
| QoS | Quality of Service |
| RIP | Routing Information Protocol |
| RJ-45 | Registered Jack 45 |
| RSVP | Resource Reservation Protocol |
| RTO / RTT / SRTT | Retransmission TimeOut / Round-Trip Time / Smoothed RTT |
| SDN | Software-Defined Networking |
| SFD | Start Frame Delimiter |
| SMTP | Simple Mail Transfer Protocol |
| SNMP | Simple Network Management Protocol |
| SONET | Synchronous Optical Network |
| SSH | Secure Shell |
| TCP | Transmission Control Protocol |
| TLD | Top-Level Domain |
| TLS | Transport Layer Security |
| TTL | Time To Live |
| TWT | Target Wake Time |
| UDP | User Datagram Protocol |
| URL | Uniform Resource Locator |
| UTP / STP | Unshielded / Shielded Twisted Pair |
| VC | Virtual Circuit |
| VLAN | Virtual Local Area Network |
| VLSM | Variable-Length Subnet Masking |
| VoIP | Voice over Internet Protocol |
