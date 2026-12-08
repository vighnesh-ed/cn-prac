# CN PRACTICAL EXAM — WRITE-UP GUIDE (Theory + Pseudocode + Commands + Viva)

**Name:** Vighnesh Kumar Gupta | **Roll:** 43 | **Class:** TY CS, Div L, Batch 2 | **PRN:** 12412160 | **Subject:** Computer Networks (CS3213)

---

## HOW TO USE THIS FILE

Before the practical you write **2–4 pages of theory** on the sheet. Every experiment below is already split into the parts you copy onto the sheet, in this order:

| Part | What you write | Sheet space |
|---|---|---|
| 1. Aim | One line, copied from the experiment list | 2 lines |
| 2. Theory | The concept in your own simple words, with the diagrams | 1½ – 2½ pages |
| 3. Algorithm / pseudocode | **Coding experiments:** the pseudocode (NOT the full program). **Packet Tracer experiments:** the commands | ½ – 1 page |
| 4. Sample output / verification | What the output looks like and which command proves it worked | few lines |
| 5. Conclusion | One line | 1–2 lines |
| 6. Viva | **Do not write this.** Read it the night before. | — |

**Language plan (as you told me):** C++ for Experiments **1, 3, 4**. Java for all the socket and simulation programs (**5, 6, 7, 10, 11, 12, 13, 16, 17, 18, 19**). Experiments **2a, 2b, 8, 9, 15** are Packet Tracer / commands only: theory and the commands, no code. **14** is a Wireshark analysis experiment: theory and header diagrams, no code.

**Why pseudocode and not code:** the programs are long (100–300 lines). The pseudocode below is the exact logic of the programs you will run, so if the examiner asks "explain your program", you can explain it from the sheet.

**Diagrams:** copy the arrow diagrams as drawn. They earn marks and they also help you remember the flow.

---

## ONE-PAGE CHEAT SHEET (read this the morning of the exam)

| Item | Value |
|---|---|
| Ethernet II header | 14 B (dst MAC 6, src MAC 6, EtherType 2). EtherType: IPv4 0x0800, ARP 0x0806, IPv6 0x86DD. FCS 4 B at the end. Frame 64 – 1518 B. MTU 1500 |
| IPv4 header | 20 B minimum (IHL × 4). Protocol: ICMP 1, TCP 6, UDP 17, OSPF 89 |
| TCP header | 20 B minimum (data offset × 4). Flags: URG ACK PSH RST SYN FIN |
| UDP header | 8 B: src port, dst port, length, checksum |
| Well-known ports | HTTP 80, HTTPS 443, FTP 21, SSH 22, Telnet 23, SMTP 25, DNS 53, DHCP 67/68, RIP 520/UDP |
| TCP handshake | SYN → SYN-ACK → ACK. Close: FIN → ACK → FIN → ACK |
| Hamming bits | 2^r ≥ m + r + 1 (m = data bits, r = check bits) |
| CRC | Append (divisor length − 1) zeros, divide modulo-2 (XOR), remainder replaces the zeros. Receiver remainder 0 = no error |
| Subnet hosts | 2^h − 2 (h = host bits). Subnets = 2^s (s = borrowed bits) |
| Stop-and-wait efficiency | 1 / (1 + 2a), a = propagation time / transmission time |
| Max window | Go-Back-N: 2^m − 1. Selective Repeat: 2^(m−1) |
| Admin distance | Connected 0, Static 1, EIGRP 90, OSPF 110, RIP 120 |
| OSPF cost | 10^8 / bandwidth (bps). Hello 10 s, Dead 40 s (broadcast links). Multicast 224.0.0.5 / .6 |
| RIP | Hop count, max 15 (16 = unreachable). Update 30 s. v2 multicast 224.0.0.9. UDP 520 |

---
---

# EXPERIMENT 1 — LINE CODING (C++)

`Language: C++`  `Sheet plan: 3 pages (theory 2, pseudocode 1)`

## Aim
Write a program in C++ to implement Unipolar NRZ, Polar NRZ, NRZ-Inverted, Bipolar encoding, Manchester encoding and Differential Manchester encoding.

## Theory

### 1. What is line coding?
Our computer holds data as bits (0 and 1). A wire can only carry a **voltage**. **Line coding** is the rule that converts a stream of bits into a sequence of voltage levels (a digital signal) so that the receiver can read the same bits back.

```
 DATA BITS  ──►  [ LINE ENCODER ]  ──►  VOLTAGE SIGNAL on the wire  ──►  [ LINE DECODER ]  ──►  DATA BITS
 1 0 1 1 0        (the rule)              +V / 0 / -V levels                 (reverse rule)         1 0 1 1 0
```

### 2. Words you must know
- **Data element** = one bit (the smallest piece of information). **Signal element** = one level / one pulse (the smallest piece of signal).
- **Data rate** = bits per second (bps). **Signal rate (baud)** = signal elements per second. Schemes that use two signal elements per bit (Manchester) need double the baud, i.e. more bandwidth.
- **DC component** = a long-term average voltage that is not zero. Wires with transformers or capacitors cannot pass DC, so a DC component is **bad**.
- **Synchronization (self-clocking)** = the receiver must know where one bit ends and the next begins. Long runs of the same bit give no transitions, so the receiver's clock can drift. Schemes with regular transitions are **self-synchronizing**.
- **Baseline wandering** = the receiver's idea of "zero" drifts when there are long runs of the same level.

### 3. Classification
```
                         LINE CODING
          ┌────────────────┼──────────────────┐
       UNIPOLAR          POLAR             BIPOLAR
      (one polarity)  (+ and − levels)   (+, 0, − levels)
          │         ┌──────┼───────┐          │
     Unipolar NRZ  NRZ    RZ   Biphase     AMI (Alternate
     Unipolar RZ  (NRZ-L, (+V,0,−V)  │      Mark Inversion)
                   NRZ-I)         Manchester
                                  Differential Manchester
```

### 4. The schemes (input used everywhere below: **10110**)

| # | Scheme | Rule | Good | Bad |
|---|---|---|---|---|
| 1 | **Unipolar NRZ** | 1 → +V, 0 → 0 V. Level stays for the whole bit time (NRZ = Non-Return-to-Zero) | Simplest, cheap | Big DC component, no synchronization on long runs of 1s or 0s |
| 2 | **Unipolar RZ** | 1 → +V for the first half bit, then back to 0. 0 → 0 | Some transitions for 1s | Still has DC, 0s give no transition, needs more bandwidth |
| 3 | **Polar NRZ-L** (Level) | Level shows the bit: 1 → +V, 0 → −V (or the opposite convention; my program asks which one) | Less DC than unipolar | Long runs of the same bit lose synchronization |
| 4 | **Polar NRZ-I** (Invert on 1) | A **1 toggles** the level; a **0 keeps** the previous level | A long run of 1s gives transitions; reads "change", not "level" | A long run of 0s gives no transition |
| 5 | **Polar RZ** | 1 → +V then 0; 0 → −V then 0. Every bit returns to zero in the middle | Transition in every bit (self-clocking) | Needs 3 levels and twice the bandwidth |
| 6 | **Bipolar AMI** | 0 → 0 V. 1s **alternate** between +V and −V | No DC component, easy error detection (two same-sign pulses in a row = error) | Long run of 0s gives no transition |
| 7 | **Manchester** | **Mid-bit transition in every bit.** 1 → low-to-high (−V → +V), 0 → high-to-low (+V → −V) (IEEE 802.3 style, as in my program) | Self-clocking, no DC | Needs double bandwidth |
| 8 | **Differential Manchester** | **Always a mid-bit transition** (used for the clock). A **0 adds an extra transition at the start** of the bit; a 1 has none | Self-clocking, no DC, immune to wire polarity swap | Needs double bandwidth, more complex |

### 5. Waveforms for the data **1 0 1 1 0** (draw these on the sheet)

```
Unipolar NRZ
  +V ────────┐       ┌───────────────┐        
  0          └───────┘               └─────── 
  -V                                          
  bits     1       0       1       1       0    

Unipolar RZ
  +V ────┐           ┌───┐   ┌───┐            
  0      └───────────┘   └───┘   └─────────── 
  -V                                          
  bits     1       0       1       1       0    

Polar NRZ-L
  +V ────────┐       ┌───────────────┐        
  0          │       │               │        
  -V         └───────┘               └─────── 
  bits     1       0       1       1       0    

Polar NRZ-I
  +V ────────────────┐       ┌─────────────── 
  0                  │       │                
  -V                 └───────┘                
  bits     1       0       1       1       0    

Polar RZ
  +V ────┐           ┌───┐   ┌───┐            
  0      └───┐   ┌───┘   └───┘   └───┐   ┌─── 
  -V         └───┘                   └───┘    
  bits     1       0       1       1       0    

Bipolar AMI
  +V ────────┐               ┌───────┐        
  0          └───────┐       │       └─────── 
  -V                 └───────┘                
  bits     1       0       1       1       0    

Manchester
  +V     ┌───────┐       ┌───┐   ┌───────┐    
  0      │       │       │   │   │       │    
  -V ────┘       └───────┘   └───┘       └─── 
  bits     1       0       1       1       0    

Differential Manchester
  +V     ┌───┐   ┌───────┐       ┌───┐   ┌─── 
  0      │   │   │       │       │   │   │    
  -V ────┘   └───┘       └───────┘   └───┘    
  bits     1       0       1       1       0
```
(Level names: +V = positive, 0 = zero, −V = negative. NRZ-L here uses 1 = +V, 0 = −V; my program asks which convention to use. Differential Manchester here starts from the low level.)

### 6. How to remember
- NRZ-L: the **level** is the bit. NRZ-I: a **1 = Invert**. AMI: **A**lternate **M**ark (1) **I**nversion. 
- Manchester: the **middle** of the bit always flips. Differential: **0 = flip at the start too**.
- Which codes have no DC? Bipolar AMI, Manchester, Differential Manchester (average voltage is zero). Which are self-clocking? Manchester, Differential Manchester, Polar RZ.

## Pseudocode (the logic of my C++ program)

```
// every encoder returns the signal as a list of level tokens like "+V 0 -V ..."

function uniPolar_NRZ(bits):                    // 1 -> +V, 0 -> 0
    for each bit b in bits:
        if b == '1': append "+V"
        else if b == '0': append "0"
        else: return "Invalid bits"

function polar_NRZL(bits):
    read convention c   (0: 1->+V/2, 0->-V/2     1: opposite)
    for each bit b: append level according to c

function polar_NRZI(bits):                      // 1 toggles, 0 keeps
    level = chosen starting level
    for each bit b:
        if b == '1': level = opposite(level)
        append level

function bipolar_AMI(bits):
    last = -V                                   // so that the first 1 becomes +V
    for each bit b:
        if b == '0': append "0"
        else: last = opposite(last); append last

function manchester(bits):                      // two levels per bit
    for each bit b:
        if b == '1': append "-V +V"             // low to high
        else:        append "+V -V"             // high to low

function diff_manchester(bits):
    read starting level (L or H)
    for each bit b:
        if b == '0': level = opposite(level)    // extra transition at the start
        append level                            // first half
        level = opposite(level)                 // mid-bit transition ALWAYS
        append level                            // second half

function generateWaveformSVG(bits, signal, filename):
    split signal into tokens, convert each token to a number (+V=+1, 0=0, -V=-1)
    for each token: x = x + step;  draw a vertical line if the level changed, then a horizontal line
    write the lines as an SVG file (open it in a browser)

main():
    read the bit string
    loop: print menu 1..8 (schemes), 9 = exit
          call the chosen encoder, print the signal, call generateWaveformSVG
```

## Sample Input / Output (bits = 10110)

```
1 Unipolar NRZ            +V 0 +V +V 0
2 Unipolar RZ             +V 0 0 0 +V 0 +V 0 0 0
3 Polar NRZ-L             +V/2 -V/2 +V/2 +V/2 -V/2
4 Polar NRZ-I             +V/2 +V/2 -V/2 +V/2 +V/2
5 Polar RZ                +V/2 0 -V/2 0 +V/2 0 +V/2 0 -V/2 0
6 Bipolar AMI             +V 0 -V +V 0
7 Manchester              -V +V +V -V -V +V -V +V +V -V
8 Differential Manchester -V +V -V +V +V -V -V +V -V +V
```
Each choice also saves `<scheme>_waveform.svg`. Open it in a browser and screenshot it.

## Conclusion
All the line-coding schemes were implemented in C++ and their waveforms were generated. Manchester and Differential Manchester are self-synchronizing with no DC component, at the cost of twice the bandwidth.

## Viva — Questions and Answers
1. **What is line coding?** Converting a bit stream into a digital voltage signal so that it can be sent over a wire and recovered by the receiver.
2. **What does NRZ mean?** Non-Return-to-Zero: the signal holds its level for the whole bit time and never goes back to zero in the middle of the bit.
3. **Difference between NRZ-L and NRZ-I?** In NRZ-L the level itself is the bit. In NRZ-I a 1 inverts (toggles) the previous level and a 0 leaves it unchanged.
4. **What is the DC component and why is it a problem?** A non-zero average voltage. Transformers and capacitors in the line block it, so the signal gets distorted.
5. **Which schemes have no DC component?** Bipolar AMI, Manchester, Differential Manchester.
6. **How does Bipolar AMI work?** 0 is zero volts. Every 1 alternates between +V and −V. Two same-polarity pulses in a row would show an error.
7. **What problem do long runs of 0s cause in AMI and NRZ-I?** No transitions, so the receiver loses clock synchronization (fixed by B8ZS / HDB3 scrambling or by Manchester coding).
8. **How is Manchester different from Differential Manchester?** Manchester: the direction of the mid-bit transition carries the bit. Differential Manchester: a mid-bit transition always exists (clock); the bit is carried by whether there is a transition at the start of the bit (0 = yes, 1 = no).
9. **Which is used in Ethernet?** Manchester (10 Mbps Ethernet, IEEE 802.3). Differential Manchester is used in Token Ring.
10. **Why does Manchester need twice the bandwidth?** It uses two signal elements (two levels) for every data bit.
11. **What is the difference between bit rate and baud rate?** Bit rate = bits per second. Baud = signal changes per second. For Manchester, baud = 2 × bit rate.
12. **What is self-synchronization?** The signal itself carries timing information (transitions) so the receiver can recover the clock without a separate clock wire.
13. **Why does Unipolar have a large DC component?** Because the signal is positive (or zero) all the time, so the average is not zero.
14. **What does the starting level mean in my program?** NRZ-I and Differential Manchester depend on the previous level, so the first bit needs a starting level (L = −V or H = +V).

---
---

# EXPERIMENT 2A — SMALL LAN SETUP AND NETWORKING COMMANDS

`Tool: Windows Command Prompt (hands-on)`  `Sheet plan: 4 pages (theory 2, command table 2)`

## Aim
To set up a small wired and wireless network of 2 to 4 computers using a hub / switch / access point, to assign unique IP addresses, and to use the network commands ping, pathping, ipconfig/ifconfig, arp, netstat, nbtstat, nslookup, route, traceroute/tracert and nmap.

## Theory

### 1. LAN and its devices
A **LAN (Local Area Network)** connects computers in a small area (room, lab, building). The devices:

| Device | OSI layer | What it does |
|---|---|---|
| **Hub** | 1 (Physical) | Repeats every incoming signal to **all** other ports. One collision domain, half duplex. Dumb and slow. |
| **Switch** | 2 (Data Link) | Learns MAC addresses and forwards a frame **only to the right port**. Each port is its own collision domain, full duplex. |
| **Access Point (AP)** | 1–2 | Connects wireless clients (Wi-Fi) to the wired LAN. Identified by an **SSID**. |
| **Router** | 3 (Network) | Connects different networks and forwards packets by IP address. |
| **NIC (LAN card)** | 1–2 | The network interface card in each PC. It has a unique 48-bit **MAC address**. |

### 2. Topology of our lab (star)
```
            ┌────────────────┐
  PC1 ──────┤                │
  PC2 ──────┤  SWITCH / HUB  ├──────  Access Point ))) ))) Laptop (Wi-Fi)
  PC3 ──────┤                │
  PC4 ──────┤                │
            └────────────────┘
   Every PC has its own cable to the central device (STAR topology).
   If one cable fails only that PC is affected.
```

### 3. Cables
- **UTP (Unshielded Twisted Pair)** cable with **RJ-45** connectors. Cat5e supports 100 Mbps – 1 Gbps, maximum length 100 m.
- **Straight-through cable** (same standard at both ends, T568B–T568B): PC ↔ Switch/Hub, Switch ↔ Router. 
- **Crossover cable** (T568A at one end, T568B at the other): PC ↔ PC, Switch ↔ Switch. (Modern NICs have Auto-MDIX and do not need it.)
- **T568B colour order (pin 1 → 8):** white-orange, orange, white-green, blue, white-blue, green, white-brown, brown.

**Preparing a cable:** strip the jacket (~2.5 cm) → untwist the pairs → arrange in T568B order → cut the ends level → insert fully into the RJ-45 plug → crimp → test with a cable tester (all 8 LEDs light in order).

### 4. Installing and configuring
1. **Install the LAN card** (or enable the built-in NIC) and install its driver. Check in Device Manager → Network adapters.
2. Connect each PC to the switch with a straight-through cable. The link LED turns on.
3. **Assign unique IPs in the same subnet** (Control Panel → Network and Sharing → Change adapter settings → Properties → IPv4):

| PC | IP address | Subnet mask |
|---|---|---|
| PC1 | 192.168.10.11 | 255.255.255.0 |
| PC2 | 192.168.10.12 | 255.255.255.0 |
| PC3 | 192.168.10.13 | 255.255.255.0 |
| PC4 | 192.168.10.14 | 255.255.255.0 |

   Two PCs must never have the same IP (address conflict). If DHCP fails Windows self-assigns **169.254.x.x (APIPA)**.
4. **Access point setup:** connect the AP to the switch, open its page (for example 192.168.0.1), set the **SSID**, the security mode **WPA2-PSK (AES)** and a password, the channel (1, 6 or 11 to avoid overlap), and enable DHCP. Then connect the laptop to the SSID.
5. **Test with `ping`.** 

### 5. The commands (hands-on)

| Command | Purpose | What to look at in the output |
|---|---|---|
| `ping 192.168.10.12` | Tests reachability using ICMP echo request/reply | `Reply from…`, `time=` (delay), `TTL=`, `Lost = 0 (0% loss)`. Useful flags: `-t` (continuous), `-n 10` (count), `-l 1000` (size) |
| `pathping -n -q 3 -h 8 8.8.8.8` | `tracert` plus packet-loss statistics for every hop (takes a few minutes) | Loss % at each router |
| `ipconfig` / `ipconfig /all` | Shows IP, mask, gateway, DNS server, **MAC address**, DHCP info | `/release`, `/renew` (renew DHCP lease), `/flushdns` |
| `ifconfig` / `ip a` (Linux) | Same as `ipconfig` on Linux | `inet` = IP, `ether` = MAC |
| `arp -a` | Shows the ARP cache (IP address → MAC address) | `dynamic` = learned, `static` = manual. `arp -d` deletes entries |
| `netstat -an` | Lists connections and listening ports | State: LISTENING, ESTABLISHED, TIME_WAIT. `-o` shows the PID, `-r` shows the route table, `-s` shows statistics |
| `nbtstat -n` / `nbtstat -a PCNAME` | NetBIOS names (Windows file sharing) of this PC / a remote PC | Name table and status |
| `nslookup example.com` | Asks a DNS server for the IP of a name (and the reverse) | Server used, answer, `Non-authoritative answer` |
| `route print` | Shows the routing table | `0.0.0.0` with a gateway = default route. `route add` / `route delete` change it |
| `tracert -d 8.8.8.8` / `traceroute` (Linux) | Shows every router on the path | Works by sending packets with TTL = 1, 2, 3, …; each router that drops the packet replies "TTL exceeded" |
| `nmap 192.168.10.0/24` | Scans hosts and open ports (security tool) | `-sn` host discovery, `-p 80` one port, `-sV` service version, `-O` OS guess |

### 6. How the key commands work (short)
- **ping:** sends an **ICMP Echo Request** and waits for an **Echo Reply**. The round-trip time shows the delay. Packet loss shows a bad link.
- **tracert:** sends packets with TTL 1, then 2, then 3… Each router subtracts 1 from the TTL; the router that makes it 0 sends back **ICMP Time Exceeded**. In this way every hop is discovered.
- **arp:** before sending a frame on the LAN a PC needs the destination MAC. It broadcasts "who has 192.168.10.12?" and the owner replies with its MAC. The answer is cached.
- **nslookup:** a DNS query over UDP port 53.

## Procedure on the sheet (steps to write)
1. Connect the PCs to the switch/hub with straight-through cables. 2. Assign IPs from the table. 3. `ipconfig /all` on each PC. 4. `ping` the other PCs. 5. Configure the AP, connect the laptop by Wi-Fi, ping again. 6. Run each remaining command and note the output.

## Sample output (what to expect, write 2–3 lines)
```
C:\> ping 192.168.10.12
Reply from 192.168.10.12: bytes=32 time<1ms TTL=128
Packets: Sent = 4, Received = 4, Lost = 0 (0% loss)
```

## Conclusion
A small wired and wireless LAN was set up, unique IP addresses were assigned, and connectivity and network information were verified with ping, ipconfig, arp, netstat, nslookup, route, tracert and nmap.

## Viva — Questions and Answers
1. **Hub vs switch?** A hub repeats every frame to all ports (one collision domain). A switch learns MAC addresses and forwards only to the destination port.
2. **Which cable connects PC to switch, and PC to PC?** Straight-through for PC–switch; crossover for PC–PC (older NICs).
3. **What is a MAC address and how long is it?** The 48-bit hardware address of the NIC, written as six hex bytes. Unique, burned in by the manufacturer.
4. **What is an IP address and subnet mask?** A logical 32-bit address. The mask says which part is the network and which part is the host.
5. **Why must the IP be unique?** Two hosts with the same IP cause an address conflict and traffic goes to the wrong machine.
6. **What protocol does ping use?** ICMP (echo request / echo reply).
7. **What does TTL mean in the ping reply?** Time To Live: the remaining router hops. It is decreased by 1 at each router. Windows starts at 128, Linux at 64.
8. **How does tracert work?** It sends packets with increasing TTL; routers return ICMP Time Exceeded, which reveals the path.
9. **Difference between tracert and pathping?** pathping also measures loss and delay at each hop over a longer time.
10. **What does `arp -a` show?** The cache that maps IP addresses to MAC addresses.
11. **What does `netstat -an` show?** All active connections and listening ports, numerically.
12. **What does `nslookup` do?** Queries DNS to translate a name to an IP address (or the reverse).
13. **What is the default route in `route print`?** 0.0.0.0 mask 0.0.0.0 via the gateway: used when no other route matches.
14. **What is nmap used for?** Network scanning: discovering live hosts and open ports/services.
15. **What is an SSID? What is WPA2?** SSID = name of the Wi-Fi network. WPA2 = the security standard (AES encryption, pre-shared key).
16. **What is APIPA?** The 169.254.0.0/16 address Windows gives itself when no DHCP server answers.
17. **Linux equivalents?** `ifconfig`/`ip a`, `traceroute`, `route -n`/`ip route`, `ss`/`netstat`, `dig`.

---
---

# EXPERIMENT 2B — SWITCH AND ROUTER CONFIGURATION USING CISCO PACKET TRACER, AND SWITCH PORT ASSIGNMENT

`Tool: Cisco Packet Tracer`  `Sheet plan: 4 pages (theory 2, commands 2)`

## Aim
To configure a switch and a router using Cisco Packet Tracer and to assign switch ports to VLANs.

## Theory

### 1. Switch operation (Layer 2)
A switch keeps a **MAC address table** (MAC → port) and does five things:
```
  Frame arrives on port Fa0/1
        │
        ├─ LEARN   : record  source MAC → Fa0/1  in the table
        ├─ FORWARD : destination MAC known   → send only out of that port
        ├─ FLOOD   : destination unknown or broadcast → send out of every port except the incoming one
        ├─ FILTER  : destination is on the same port → drop it
        └─ AGE     : entries not seen for 300 s are removed
```

### 2. VLAN (Virtual LAN)
A VLAN splits one physical switch into several **logical** networks. Each VLAN is its own **broadcast domain** and its own IP subnet.
- Benefits: smaller broadcast domains, security (Sales cannot see HR), easy management.
- VLAN IDs: 1–4094 (normal range 1–1005). VLAN 1 is the default.
- **Access port** = belongs to one VLAN, connects an end device (PC).
- **Trunk port** = carries many VLANs between switches or to a router. Frames are tagged using **IEEE 802.1Q** (a 4-byte tag containing the 12-bit VLAN ID).
- Different VLANs can talk only through a **router (Layer 3)**.

### 3. Router-on-a-stick (inter-VLAN routing)
```
   PC1 (VLAN10) ──Fa0/1┐                              ┌── Gi0/0.10  192.168.10.1   (VLAN 10 gateway)
   PC2 (VLAN10) ──Fa0/2┤  SWITCH  ══ trunk (Gi0/1) ══ ROUTER ──┤
   PC3 (VLAN20) ──Fa0/3┤                                    └── Gi0/0.20  192.168.20.1   (VLAN 20 gateway)
   PC4 (VLAN20) ──Fa0/4┘
```
One physical router link carries all VLANs. The router has one **sub-interface** per VLAN with `encapsulation dot1Q <vlan-id>` and an IP that is the default gateway of that VLAN.

### 4. Cisco IOS command modes
```
 Router>                     User EXEC      (limited, view only)
    │  enable
 Router#                     Privileged EXEC (all show commands, copy, reload)
    │  configure terminal
 Router(config)#             Global configuration (hostname, passwords, routes)
    │  interface fa0/0
 Router(config-if)#          Interface configuration (IP address, no shutdown)
    │  exit  → back one level      end / Ctrl+Z → back to Privileged EXEC
```

### 5. Port security (switch port assignment, extra)
Limits which MAC addresses may use a port. Violation modes: **protect** (drop silently), **restrict** (drop + log), **shutdown** (port goes err-disabled).

## Procedure (Packet Tracer)
1. Place 1 router, 1 switch (2960), 4 PCs. 2. Cables: copper straight-through PC–switch and switch–router. 3. Give each PC an IP and its VLAN gateway (below). 4. Configure the switch. 5. Configure the router. 6. Test with ping.

| Device | Port | IP | Mask | Gateway |
|---|---|---|---|---|
| PC1 | Fa0/1 (VLAN 10) | 192.168.10.2 | 255.255.255.0 | 192.168.10.1 |
| PC2 | Fa0/2 (VLAN 10) | 192.168.10.3 | 255.255.255.0 | 192.168.10.1 |
| PC3 | Fa0/3 (VLAN 20) | 192.168.20.2 | 255.255.255.0 | 192.168.20.1 |
| PC4 | Fa0/4 (VLAN 20) | 192.168.20.3 | 255.255.255.0 | 192.168.20.1 |

## Commands

### A. Basic router configuration
```
Router> enable
Router# configure terminal
Router(config)# hostname R1
R1(config)# no ip domain-lookup
R1(config)# enable secret cisco123              ! encrypted privileged password
R1(config)# line console 0
R1(config-line)# password cons123
R1(config-line)# login
R1(config-line)# exit
R1(config)# banner motd #Authorised access only#
R1(config)# interface fastEthernet0/0
R1(config-if)# ip address 192.168.1.1 255.255.255.0
R1(config-if)# no shutdown                      ! interfaces are DOWN by default
R1(config-if)# exit
R1(config)# end
R1# copy running-config startup-config          ! save (or: write memory)
```

### B. Switch: VLANs and switch port assignment
```
Switch> enable
Switch# configure terminal
Switch(config)# hostname SW1
SW1(config)# vlan 10
SW1(config-vlan)# name SALES
SW1(config-vlan)# exit
SW1(config)# vlan 20
SW1(config-vlan)# name HR
SW1(config-vlan)# exit
SW1(config)# interface range fastEthernet0/1 - 2    ! ports for VLAN 10
SW1(config-if-range)# switchport mode access
SW1(config-if-range)# switchport access vlan 10
SW1(config-if-range)# exit
SW1(config)# interface range fastEthernet0/3 - 4    ! ports for VLAN 20
SW1(config-if-range)# switchport mode access
SW1(config-if-range)# switchport access vlan 20
SW1(config-if-range)# exit
SW1(config)# interface gigabitEthernet0/1           ! uplink to the router
SW1(config-if)# switchport mode trunk
SW1(config-if)# end
SW1# copy running-config startup-config
```
Optional port security on a port:
```
SW1(config-if)# switchport port-security
SW1(config-if)# switchport port-security maximum 1
SW1(config-if)# switchport port-security mac-address sticky
SW1(config-if)# switchport port-security violation shutdown
```

### C. Router-on-a-stick
```
R1(config)# interface gigabitEthernet0/0
R1(config-if)# no shutdown
R1(config-if)# exit
R1(config)# interface gigabitEthernet0/0.10
R1(config-subif)# encapsulation dot1Q 10
R1(config-subif)# ip address 192.168.10.1 255.255.255.0
R1(config-subif)# exit
R1(config)# interface gigabitEthernet0/0.20
R1(config-subif)# encapsulation dot1Q 20
R1(config-subif)# ip address 192.168.20.1 255.255.255.0
R1(config-subif)# end
```
(A static route looks like: `ip route 192.168.2.0 255.255.255.0 10.0.0.2` = network, mask, next hop.)

### D. Verification
```
SW1# show vlan brief               ! which port is in which VLAN
SW1# show interfaces trunk         ! trunk port and allowed VLANs
SW1# show mac address-table        ! MAC → port table (learning)
R1#  show ip interface brief       ! interface status (up/up) and IPs
R1#  show running-config           ! the whole configuration
R1#  show ip route                 ! C = connected, S = static
PC1> ping 192.168.10.3             ! same VLAN: works
PC1> ping 192.168.20.2             ! other VLAN: works only through the router (the first ping may time out because of ARP)
```

## Conclusion
The switch was configured with VLANs and port assignment, the router was configured with basic settings and router-on-a-stick, and communication within and between VLANs was verified.

## Viva — Questions and Answers
1. **What are the IOS modes?** User EXEC (`>`), Privileged EXEC (`#`), Global config, Interface config.
2. **Difference between `running-config` and `startup-config`?** Running is in RAM (lost at reload). Startup is in NVRAM (kept). `copy run start` saves.
3. **Why `no shutdown`?** Router interfaces are administratively down by default.
4. **What is a VLAN? Why use it?** A logical broadcast domain on a switch: smaller broadcast domains, better security, flexible grouping.
5. **Access port vs trunk port?** Access = one VLAN, end device. Trunk = many VLANs, tagged with 802.1Q, between switches/routers.
6. **How do two VLANs communicate?** Only through a Layer-3 device (router or Layer-3 switch).
7. **What is router-on-a-stick?** One router interface split into sub-interfaces, one per VLAN, connected to a trunk.
8. **What does `encapsulation dot1Q 10` do?** Tells the sub-interface to handle frames tagged with VLAN 10.
9. **What does a switch do with an unknown destination MAC?** Floods it out of all ports except the incoming one.
10. **How does a switch learn?** From the **source** MAC address of each incoming frame.
11. **What is port security?** It limits the MAC addresses allowed on a port; a violation can shut the port.
12. **What does `show vlan brief` show?** VLAN IDs, names and the access ports in each.
13. **What does `enable secret` do compared with `enable password`?** `enable secret` stores the password encrypted (MD5/hashed); `enable password` is plain text.
14. **What is the default VLAN?** VLAN 1; all ports are in it at start.
15. **Why did the first ping time out?** ARP resolution takes the first packet.
16. **Which cable connects a router directly to a PC?** Crossover (a router port and a PC NIC are the same type of interface). Router to switch uses straight-through.

---
---

# EXPERIMENT 3 — HAMMING CODE FOR 7/8-BIT ASCII, PEER TO PEER, WITH WIRESHARK (C++)

`Language: C++`  `Sheet plan: 4 pages (theory 2½, pseudocode 1, output ½)`

## Aim
Write a program for error detection and correction of 7/8-bit ASCII codes using Hamming codes, and demonstrate the captured packet traces using Wireshark in peer-to-peer mode.

## Theory

### 1. Why error control?
Noise on a channel can flip bits. Two ways to handle it:
- **Error detection:** find out that an error happened (parity, checksum, CRC), then ask for retransmission.
- **Error correction:** find **which bit** is wrong and fix it without retransmission (Hamming code). This is called **forward error correction**.

### 2. Hamming distance
The **Hamming distance** between two code words is the number of positions in which they differ (`1011` and `1001` → distance 1). If the **minimum distance of a code is d**:
- it can **detect** up to `d − 1` bit errors,
- it can **correct** up to `t` errors where `d ≥ 2t + 1`.
Hamming code has d = 3, so it **corrects 1 bit** (or detects 2 bits).

### 3. The idea of Hamming code (R. W. Hamming, 1950)
We add extra **check (parity) bits** to the `m` data bits. Together they make `n = m + r` bits. Each parity bit checks a **different group** of positions. When an error happens, the pattern of failed checks (the **syndrome**) points to the wrong position directly.

**How many check bits?** The syndrome (r bits) must be able to say "no error" or "error at one of n positions":

```
        2^r  ≥  m + r + 1
```
| Data bits m | r | Total n | Why |
|---|---|---|---|
| 7 (ASCII) | 4 | 11 | 2⁴ = 16 ≥ 7 + 4 + 1 = 12 |
| 8 (extended ASCII) | 4 | 12 | 2⁴ = 16 ≥ 8 + 4 + 1 = 13 |

### 4. Where do the parity bits go?
Positions are numbered **1, 2, 3 … n** (in my program position 1 is the **rightmost** bit). Parity bits sit at the **powers of two**: positions 1, 2, 4, 8. All other positions hold data.

**Which positions does each parity bit check?** Write the position numbers in binary. Parity bit **P_k** checks every position that has a **1 in bit k**:

| Parity | Checks positions (n = 11) | Rule |
|---|---|---|
| P1 | 1, 3, 5, 7, 9, 11 | binary ends in …1 |
| P2 | 2, 3, 6, 7, 10, 11 | second bit is 1 |
| P4 | 4, 5, 6, 7 | third bit is 1 |
| P8 | 8, 9, 10, 11 | fourth bit is 1 |

We use **even parity**: each group (parity bit included) must contain an even number of 1s.

### 5. Worked example — send the character 'A'
ASCII 'A' = 65 = **1000001** (7 bits). Data bits go into positions 11, 10, 9, 7, 6, 5, 3 (MSB first).

```
 Position :  11  10   9   8   7   6   5   4   3   2   1
 Role     :  d6  d5  d4  P8  d3  d2  d1  P4  d0  P2  P1
 Data     :   1   0   0   .   0   0   0   .   1   .   .
```
- P1 (positions 1,3,5,7,9,11): bits 3→1, 5→0, 7→0, 9→0, 11→1 → two 1s → even → **P1 = 0**
- P2 (2,3,6,7,10,11): 3→1, 6→0, 7→0, 10→0, 11→1 → two 1s → **P2 = 0**
- P4 (4,5,6,7): 5, 6, 7 all 0 → **P4 = 0**
- P8 (8,9,10,11): 9→0, 10→0, 11→1 → one 1 → **P8 = 1** (to make it even)

```
 Transmitted code word (positions 11 → 1) :   1 0 0 1 0 0 0 0 1 0 0   =  10010000100
```

### 6. Receiver — finding and fixing the error
Suppose the bit at **position 6** is flipped in transit: received `10010100100`.
Recompute every group (parity bit included):

| Check | Positions | Count of 1s | Result |
|---|---|---|---|
| C1 | 1,3,5,7,9,11 | 1 (pos 3) + 1 (pos 11) = 2 | even → 0 |
| C2 | 2,3,6,7,10,11 | pos 3, 6, 11 = 3 | odd → **1** |
| C4 | 4,5,6,7 | pos 6 = 1 | odd → **1** |
| C8 | 8,9,10,11 | pos 8, 11 = 2 | even → 0 |

```
 Syndrome = C8 C4 C2 C1 = 0 1 1 0 = 6   →  the error is at position 6  →  flip it back  →  10010000100  →  'A'
```
**Syndrome 0 = no error.**

### 7. Peer-to-peer mode (what the program does)
```
   SENDER (PC1)                                            RECEIVER (PC2)
   message "Hi!"                                           listens on a TCP port
   for every character:                                    
      encode → Hamming code word          ── TCP ─────►    for every code word received:
      flip ONE chosen bit (to simulate noise)                 compute syndrome
                                                              if syndrome ≠ 0 → correct that bit
                                                              extract data bits → character
                                                           print the corrected message
```
Limitation: Hamming corrects **only one** bit error per code word. Two errors in the same word give a wrong "correction".

## Pseudocode (C++)

```
function encode(ch, m):                          // m = 7 or 8 data bits
    r = smallest value with 2^r >= m + r + 1
    n = m + r
    code[1..n] = 0
    place the m data bits (MSB first) in the positions that are NOT powers of 2, from position n downwards
    for p = 1, 2, 4, 8, ... (while p <= n):
        code[p] = XOR of code[k] for all k in 1..n with (k AND p) != 0 and k != p     // even parity
    return code

function decode(code, n):
    syndrome = 0
    for p = 1, 2, 4, 8, ... (while p <= n):
        parity = XOR of code[k] for all k in 1..n with (k AND p) != 0                 // parity bit included
        if parity == 1: syndrome = syndrome + p
    if syndrome != 0 and syndrome <= n: code[syndrome] = NOT code[syndrome]            // correct the bit
    data = bits of code at the non-power-of-2 positions
    return (data as character, syndrome)

SENDER(message, ip, port, m, flipPos, flipChar):
    connect to ip:port (TCP)
    for i, ch in message:
        w = encode(ch, m)
        if flipPos != 0 and i == flipChar: w[flipPos] = NOT w[flipPos]                // simulated noise
        send w as text of 0/1 followed by a newline
    close

RECEIVER(port, m):
    listen on port; accept one connection
    for every line w received:
        (ch, s) = decode(w)
        print "code word", "syndrome", "error at position s" or "no error", "character"
    print the recovered message
```

## Sample Output
```
Enter one ASCII character: A
Hamming code sent     : 10010000100
Flip which position (0 = none): 6
Hamming code received : 10010100100
Syndrome = 6 -> error at position 6 from the right
Recovered character   : A
```
**Peer-to-peer run:** `hamming_receiver 7000 8` on PC2, then `hamming_sender Hello <PC2-IP> 7000 8 3 1` on PC1 (message, IP, port, data bits, flip position, which character).

## Wireshark demonstration
- Capture on the real network adapter (Wi-Fi/Ethernet). On one PC use the **Npcap Loopback Adapter**.
- Filter: `tcp.port == 7000`.
- Take screenshots of: (1) the **three-way handshake** (SYN, SYN-ACK, ACK); (2) the **PSH, ACK** packet carrying the code words; right-click → **Follow → TCP Stream** to show the code words as text (the flipped bit is visible); (3) **FIN** packets closing the connection. Do the run twice: with an error and without.

## Conclusion
The Hamming code detected and corrected a single-bit error in 7/8-bit ASCII characters; the syndrome gives the exact position of the error. The peer-to-peer traffic was captured and analysed in Wireshark.

## Viva — Questions and Answers
1. **What is the Hamming distance?** The number of bit positions in which two code words differ.
2. **How many errors can Hamming code detect and correct?** Distance 3: detects 2-bit errors, corrects 1-bit errors.
3. **Formula for the number of check bits?** 2^r ≥ m + r + 1.
4. **How many check bits for 7-bit and 8-bit data?** 4 for both (11-bit and 12-bit code words).
5. **Where are the parity bits placed?** At positions that are powers of 2: 1, 2, 4, 8.
6. **What does each parity bit check?** All positions whose binary number has a 1 in the bit that belongs to that parity bit.
7. **What is the syndrome?** The result of recomputing the parity checks. Its value is the position of the wrong bit; 0 means no error.
8. **Even or odd parity?** Even parity in my program (each group has an even number of 1s).
9. **What happens if two bits are wrong?** The syndrome points to a wrong position and the code "corrects" the wrong bit, so the data stays wrong. Hamming can't tell it from a 1-bit error.
10. **Difference between parity bit and Hamming code?** A single parity bit only detects an odd number of errors. Hamming uses several parity bits to locate and correct the error.
11. **Is Hamming code forward error correction?** Yes. The receiver corrects without asking for retransmission.
12. **What is the overhead?** For 7 data bits: 4 extra bits (36 % of the code word). It becomes smaller for longer data blocks.
13. **What is "peer to peer" here?** Two computers act as equals; one sends, the other receives directly, with no server in between.
14. **Which transport protocol did you use and why?** TCP, so that the code words arrive reliably and in order; the noise is simulated by the program itself.
15. **What did Wireshark show?** The TCP handshake, the data segment with the code words as text, and the FIN close.

---
---

# EXPERIMENT 4 — ERROR DETECTION AND CORRECTION USING CRC, PEER TO PEER, WITH WIRESHARK (C++)

`Language: C++`  `Sheet plan: 4 pages (theory 2½, pseudocode 1, output ½)`

## Aim
Write a program for error detection and correction using CRC and demonstrate the captured packet traces using Wireshark in peer-to-peer mode.

## Theory

### 1. What is CRC?
**Cyclic Redundancy Check** is the most widely used error-**detecting** code (Ethernet, Wi-Fi, ZIP, PNG). The sender computes a short check value (the **CRC**) from the data using polynomial division and appends it to the frame. The receiver repeats the division: if the remainder is **0** the frame is accepted, otherwise an error is reported.

```
 DATA (m bits)  ──►  append r zeros  ──►  divide by GENERATOR (r+1 bits)  ──►  REMAINDER (r bits)
 FRAME sent  =  DATA + REMAINDER                       (always exactly divisible by the generator)
```

### 2. Generator (divisor) and polynomial
The divisor is written as a polynomial. `x⁴ + x + 1` = **10011** (coefficients 1,0,0,1,1). Its length is `r + 1`, so the CRC is `r` bits (here 4).

| Standard | Polynomial | Bits |
|---|---|---|
| CRC-16-CCITT | x¹⁶ + x¹² + x⁵ + 1 | 10001000000100001 (default in my program) |
| CRC-32 (Ethernet) | x³² + x²⁶ + x²³ + … + x + 1 | 0x04C11DB7 |

### 3. Algorithm (modulo-2 division)
Modulo-2 arithmetic has **no carries**: addition = subtraction = **XOR**.
1. Append `r` zeros to the data.
2. Long-divide by the generator using XOR. Whenever the leading bit is 1, XOR the divisor in; otherwise shift.
3. The remaining `r` bits are the **CRC**. Replace the appended zeros with it.
4. Receiver: divide the whole received frame. Remainder 0 → accepted.

### 4. Worked example
Data = **1101011011**, divisor = **10011** (r = 4). Dividend = data + 0000 = **11010110110000**.

```
 11010110110000
 10011                      XOR at bit 0
 -----
 01001110110000
  10011                     XOR at bit 1
  -----
 00000010110000
       10011                XOR at bit 6
       -----
 00000000101000
         10011              XOR at bit 8
         -----
 00000000001110     →  remainder = 1110   ← this is the CRC
```
**Transmitted frame = 1101011011 + 1110 = 11010110111110.**
**Receiver check:** dividing 11010110111110 by 10011 leaves remainder **0000** → no error. If a bit was flipped, the remainder is non-zero → **error detected**.

### 5. What errors does CRC detect?
All single-bit errors; all double-bit errors (for a good polynomial); every odd number of bit errors (if the polynomial has `x + 1` as a factor); every **burst** error of length ≤ r; most longer bursts (probability of missing ≈ 1/2^r).

### 6. Detection vs correction
CRC is meant for **detection**; the receiver asks for retransmission. In my program the receiver also **corrects a single-bit error** by trial: it flips each bit in turn and checks whether the remainder becomes 0. The bit that gives remainder 0 is the wrong one. (This works for single-bit errors only.)

### 7. Peer-to-peer mode
```
  SENDER                                                      RECEIVER
  message → bits                                              
  compute CRC with the divisor                                
  flip chosen bit (noise simulation)      ── TCP ──►          divide the frame by the divisor
  send divisor and frame as text                              remainder 0 → "no error detected"
                                                              else → "ERROR DETECTED", try flipping each bit
                                                                     → "CORRECTED" (position, repaired frame)
```

## Pseudocode (C++)

```
function crcRemainder(bits, divisor):
    r = length(divisor) - 1
    work = bits + r zeros
    for i = 0 to length(bits) - 1:
        if work[i] == 1:
            for j = 0 to length(divisor) - 1:
                work[i + j] = work[i + j] XOR divisor[j]
    return the last r bits of work

function makeFrame(bits, divisor):       return bits + crcRemainder(bits, divisor)

function check(frame, divisor):          // returns true if the remainder is 0
    work = copy of frame
    for i = 0 to length(frame) - r - 1:
        if work[i] == 1: XOR the divisor into work starting at i
    return (last r bits of work are all 0)

SENDER(message, ip, port, divisor, flipIndex):
    bits = ASCII bits of the message
    frame = makeFrame(bits, divisor)
    if flipIndex >= 0: frame[flipIndex] = NOT frame[flipIndex]          // simulated noise
    connect (TCP) and send the divisor and the frame as text

RECEIVER(port):
    receive divisor and frame
    if check(frame, divisor):            print "no error detected"
    else:
        print "ERROR DETECTED"
        for k = 0 to length(frame) - 1:                                   // correction by trial
            frame[k] = NOT frame[k]
            if check(frame, divisor): print "corrected bit", k; break
            frame[k] = NOT frame[k]                                       // undo
        data = frame without the last r bits  →  characters
```

## Sample Output
Stand-alone check (`data = 1101011011`, `divisor = 10011`):
```
CRC remainder         : 1110
Frame sent            : 11010110111110
Received frame        : 11010110111110   → remainder 0000 → no error
Received (1 bit flipped) → remainder ≠ 0 → ERROR DETECTED → corrected
```
Peer to peer: `crc_receiver 7100` then `crc_sender Hello <IP> 7100 10001000000100001 10` (message, IP, port, divisor, bit index to flip; −1 = none). A real CRC-32 of "123456789" prints **0xCBF43926**, the Ethernet value.

## Wireshark demonstration
Filter `tcp.port == 7100`; run once without error (receiver says "no error detected") and once with a flipped bit ("ERROR DETECTED + CORRECTED"). Screenshot the handshake, the data packet (Follow TCP Stream shows the divisor and frame as text) and the FIN.

## Conclusion
CRC was used to detect errors; the receiver found the error by a non-zero remainder and corrected the single-bit error by trial. The packets were analysed in Wireshark.

## Viva — Questions and Answers
1. **What does CRC stand for?** Cyclic Redundancy Check.
2. **What is the operation used in CRC division?** Modulo-2 division: XOR, no carry or borrow.
3. **How many zeros do you append?** Length of the divisor minus 1 (r).
4. **What does the receiver do?** Divides the received frame by the same divisor; remainder 0 means no error.
5. **Which polynomial is CRC-16-CCITT?** x¹⁶ + x¹² + x⁵ + 1 (10001000000100001).
6. **What is the generator for the example `10011`?** x⁴ + x + 1.
7. **Which errors does CRC detect?** All single-bit and double-bit errors, odd numbers of errors, all bursts up to r bits long.
8. **Can CRC correct errors?** Normally no, only detect. My program corrects a single-bit error by trying every bit.
9. **CRC vs checksum vs parity?** Parity: 1 bit, weak. Checksum: sum of words (IP/TCP). CRC: polynomial division, much stronger against burst errors.
10. **Where is CRC used?** Ethernet frame (FCS, 32 bit), Wi-Fi, HDLC, PPP, storage, ZIP.
11. **What is the Ethernet FCS?** The 4-byte CRC-32 at the end of the Ethernet frame.
12. **What is the length of the CRC for a divisor of 17 bits?** 16 bits.
13. **Why must the generator's first and last bits be 1?** The leading 1 sets the degree; the final 1 (x⁰ term) makes sure a single-bit error is never divisible by the generator.
14. **Hamming vs CRC?** Hamming corrects 1 bit using few bits per word; CRC detects many more error patterns (bursts) and is used with retransmission.
15. **What is the real CRC-32 of "123456789"?** 0xCBF43926.

---
---

# EXPERIMENT 5 — ONE-BIT ARQ (STOP-AND-WAIT) OF THE SLIDING WINDOW PROTOCOL, PEER TO PEER (JAVA)

`Language: Java (UDP)`  `Sheet plan: 4 pages (theory 2½, pseudocode 1, output ½)`

## Aim
Write a program to simulate One-Bit ARQ of the Sliding Window Protocol in peer-to-peer mode and demonstrate the captured packet traces in Wireshark.

## Theory

### 1. Flow control and ARQ
- **Flow control:** the sender must not send faster than the receiver can handle.
- **ARQ (Automatic Repeat reQuest):** the receiver sends an **acknowledgement (ACK)** for good frames. If the sender gets no ACK before a **timer** expires, it **retransmits**. This gives a reliable service over an unreliable link.
- Three ARQ protocols: **Stop-and-Wait (one-bit sliding window)**, **Go-Back-N**, **Selective Repeat**.

### 2. Sliding window and the one-bit protocol
The **sliding window** protocol lets the sender have a number of unacknowledged frames, the **window size**. In the **one-bit sliding window** protocol the window size is **1** and the sequence number is a **single bit (0, 1, 0, 1 …)**. So it is the same as **Stop-and-Wait**: send one frame → wait for its ACK → send the next.

### 3. The rules
**Sender:**
1. Send frame with sequence bit `s`, start a timer (1 second in my program).
2. If `ACK s` arrives in time → flip `s` (0↔1) and send the next frame.
3. If the timer expires → **retransmit** the same frame.

**Receiver:** it expects bit `e`.
1. Frame with bit `e` arrives → accept it, send `ACK e`, flip `e`.
2. Frame with the other bit = **duplicate** (our ACK was lost) → discard it but **send the ACK again**.

**Why one bit is enough:** with window 1 there is at most one frame in flight, so the receiver only needs to tell "the new frame" from "a copy of the previous frame". Two numbers are enough.

### 4. Time diagrams
```
 (a) NORMAL                    (b) DATA FRAME LOST                 (c) ACK LOST
 Sender        Receiver        Sender        Receiver              Sender        Receiver
  │ DATA 0 ──────►│             │ DATA 0 ──X                        │ DATA 0 ──────►│ accept
  │◄────── ACK 0  │             │   (timer 1 s expires)             │      X◄─── ACK 0
  │ DATA 1 ──────►│             │ DATA 0 ──────► (retransmit)       │   (timer expires)
  │◄────── ACK 1  │             │◄────── ACK 0                      │ DATA 0 ──────►│ duplicate: discard
  │ DATA 0 ──────►│             │ DATA 1 ──────►                    │◄────── ACK 0    but ACK again
```

### 5. Frame format used in the program (text inside UDP datagrams)
```
  DATA | <seq bit> | <payload>      e.g.  DATA|0|Message 0
  ACK  | <seq bit>                  e.g.  ACK|0
```

### 6. Efficiency (utilisation)
With `Tf` = frame transmission time, `Tp` = propagation time and `a = Tp / Tf`:

```
   Efficiency = Tf / (Tf + 2·Tp) = 1 / (1 + 2a)
```
On a long link (large a) the sender sits idle waiting for the ACK, which is the weakness that Go-Back-N and Selective Repeat fix by sending several frames before waiting.

### 7. Why UDP?
UDP is connectionless and does not retransmit by itself, so it is a good base to show **our own** ARQ doing the reliability work. The loss of frames is simulated inside the receiver: it drops a frame when `random(0..99) < loss%` (fixed seed so the run repeats).

## Pseudocode (Java)

```
SENDER(receiverIP, port, totalFrames):
    socket = new DatagramSocket();  socket.setSoTimeout(1000)          // 1 s retransmission timer
    bit = 0
    for i = 0 to totalFrames - 1:
        frame = "DATA|" + bit + "|Message " + i
        acked = false
        while not acked:
            send frame in a DatagramPacket to receiverIP:port
            try:
                receive packet r                                        // waits at most 1 s
                if r == "ACK|" + bit: acked = true
                else: ignore (stale ACK)
            catch SocketTimeoutException:
                print "TIMEOUT -> retransmit frame i"                   // loop sends it again
        bit = bit XOR 1                                                 // 0 <-> 1
    print "All frames acknowledged"

RECEIVER(port, lossPercent, totalFrames):
    socket = new DatagramSocket(port)
    expected = 0;  random = new Random(seed)
    while frames delivered < totalFrames:
        receive packet p;  parse seq bit and payload
        if random.nextInt(100) < lossPercent:  print "frame LOST (simulated)";  continue     // no ACK sent
        if seq == expected:
            deliver payload;  expected = expected XOR 1
        else:
            print "duplicate, discarded"
        send "ACK|" + seq back to the sender's address and port
```

## Sample Output (my program's real run, loss 30 %, 6 frames; frame 5 is lost four times)
```
SENDER                                          RECEIVER
SEND  frame 0 (seq bit 0)                       DATA bit=0 accepted -> delivered: "Message 0"
ACK   received: ACK|0  -> next frame            ACK  0 sent
   ... frames 1 to 4 the same way ...
SEND  frame 5 (seq bit 1)                       DATA bit=1 LOST (simulated) - no ACK sent
TIMEOUT -> retransmit frame 5                   DATA bit=1 LOST (simulated) - no ACK sent
   ... three more timeouts and resends ...
SEND  frame 5 (seq bit 1)                       DATA bit=1 accepted -> delivered: "Message 5"
ACK   received: ACK|1  -> next frame            ACK  1 sent
All 6 frames delivered and acknowledged.        Receiver done. Frames delivered in order: 6
```
Run: `java OneBitReceiver 6000 30 6` first (port, loss %, frames), then `java OneBitSender 127.0.0.1 6000 6`. Use loss 0 for a clean run.

## Wireshark demonstration
Filter `udp.port == 6000`. Screenshots: (1) a DATA datagram (payload `DATA|0|Message 0`); (2) the ACK (`ACK|0`); (3) a **retransmission**: the same DATA payload twice with a gap of about 1 s. Statistics → Conversations shows the number of datagrams. (No handshake exists because UDP is connectionless.)

## Conclusion
The one-bit sliding window (stop-and-wait) protocol delivered all frames reliably despite simulated frame loss, using timeouts, retransmission and a one-bit sequence number to reject duplicates.

## Viva — Questions and Answers
1. **What is the window size in the one-bit protocol?** 1.
2. **Why is the sequence number only one bit?** At most one frame is outstanding, so only "new" and "duplicate" need to be told apart.
3. **Another name for it?** Stop-and-Wait ARQ.
4. **What is ARQ?** Automatic Repeat reQuest: error control with acknowledgements, timers and retransmission.
5. **What happens when a data frame is lost?** No ACK arrives, the timer expires, and the sender retransmits.
6. **What happens when an ACK is lost?** The sender retransmits; the receiver sees a duplicate (wrong sequence bit), discards it and sends the ACK again.
7. **What is the timeout value in your program?** 1 second (`setSoTimeout(1000)`).
8. **Disadvantage?** Poor utilisation on long or fast links: the sender waits idle for every ACK. Efficiency = 1 / (1 + 2a).
9. **How do you simulate loss?** The receiver discards a frame with a probability of `loss %` using a random number generator.
10. **Why UDP and not TCP?** TCP already provides reliability; with UDP we build the reliability ourselves.
11. **What is piggybacking?** Sending the ACK inside a data frame going the other way (not used here).
12. **What does the receiver do with a duplicate?** Discards the data but re-sends the ACK.
13. **How does this differ from Go-Back-N?** Go-Back-N allows N frames in flight; stop-and-wait allows only 1.
14. **How can the efficiency be improved?** Use a larger window (Go-Back-N / Selective Repeat), i.e. pipelining.
15. **What did you see in Wireshark?** UDP datagrams `DATA|n|…` and `ACK|n`, and the retransmitted frame ~1 s later.

---
---

# EXPERIMENT 6 — GO-BACK-N OF THE SLIDING WINDOW PROTOCOL, PEER TO PEER (JAVA)

`Language: Java (UDP)`  `Sheet plan: 4 pages (theory 2½, pseudocode 1, output ½)`

## Aim
Write a program to simulate Go-Back-N of the Sliding Window Protocol in peer-to-peer mode and demonstrate the captured packet traces in Wireshark.

## Theory

### 1. Why a bigger window?
Stop-and-wait sends one frame and waits, so on a long link the line is idle most of the time. **Pipelining** lets the sender transmit several frames before it needs an ACK. The number of frames allowed to be unacknowledged is the **sender window size N**.

### 2. Go-Back-N (GBN) — the rules
**Sender:**
- Keeps frames **base … base + N − 1** in the window. `base` = oldest unacknowledged frame, `next` = next frame to send.
- Sends frames while `next < base + N`.
- A single **timer** runs for the oldest unacknowledged frame.
- An ACK for frame `k` is **cumulative**: everything before `k` has arrived, so `base` slides forward.
- On **timeout** the sender **goes back** and retransmits **every frame from `base`** to `next − 1`, including frames that may have arrived correctly.

**Receiver (window size = 1):**
- Accepts **only the frame it expects next** (`expected`).
- If the frame is in order: deliver it, `expected = expected + 1`, send `ACK expected` (cumulative ACK, "I now want frame `expected`").
- If the frame is out of order (a gap) or lost: **discard it** and repeat the ACK for `expected`.
- It needs **no receive buffer**.

### 3. Sequence numbers and window size
With m-bit sequence numbers (0 … 2^m − 1) the maximum sender window is **2^m − 1**. If the window were 2^m, the receiver could not tell whether a frame with sequence 0 is new or a retransmission of the old frame 0.

### 4. Time diagram (window N = 4, frame 2 is lost)
```
  SENDER                                      RECEIVER (expected = 0)
  send 0 ─────────────────────────────────►  accept 0, expected = 1    ──► ACK 1
  send 1 ─────────────────────────────────►  accept 1, expected = 2    ──► ACK 2
  send 2 ──────── X  (lost)
  send 3 ─────────────────────────────────►  frame 3 ≠ expected 2: DISCARD ──► ACK 2 (again)
  send 4 ─────────────────────────────────►  frame 4: DISCARD            ──► ACK 2 (again)
  ... timer for frame 2 expires ...
  GO BACK: send 2, 3, 4, 5 again ─────────►  accept 2, 3, 4, 5 in order  ──► ACK 3, 4, 5, 6
```

### 5. Efficiency
- If the window covers the whole round trip (N ≥ 1 + 2a) the link is fully used: efficiency = 100 %.
- Otherwise efficiency = **N / (1 + 2a)**.
- Weakness: after one loss the sender retransmits many good frames (waste of bandwidth). On a very lossy link this is bad, so Selective Repeat (Experiment 7) retransmits only the bad frame.

### 6. Frame format used in the program (UDP datagram text)
`DATA|<seq>|Message <seq>` and `ACK|<next expected frame>`

## Pseudocode (Java)

```
SENDER(receiverIP, port, totalFrames, N):
    socket = new DatagramSocket();  socket.setSoTimeout(1000)          // timer for the oldest frame
    base = 0;  next = 0
    while base < totalFrames:
        while next < base + N and next < totalFrames:                  // fill the window
            send "DATA|" + next + "|Message " + next
            print "SEND frame next   window [base .. base+N-1]"
            next = next + 1
        try:
            receive ACK a                                              // "ACK|k" -> k
            if a > base: base = a                                      // cumulative ACK slides the window
        catch SocketTimeoutException:
            print "TIMEOUT -> go back, resend from frame base"
            next = base                                                // retransmit the whole window
    print "all frames acknowledged"

RECEIVER(port, lossPercent, totalFrames):
    expected = 0;  random = new Random(seed)
    loop:
        receive frame with sequence seq
        if random.nextInt(100) < lossPercent: print "LOST (simulated)"; continue    // nothing sent back
        if seq == expected:
            deliver data;  expected = expected + 1
            print "in order -> delivered"
        else:
            print "OUT OF ORDER (expected e) -> discarded"
        send "ACK|" + expected                                         // cumulative ACK
```

## Sample Output (real run: 10 frames, window 4, loss 25 %)
```
SEND frame 0..3  window [0..3]                    Frame 0 in order -> delivered   (ACK 1)
ACK 1 received -> base = 1                        Frame 1 in order -> delivered   (ACK 2)
SEND frame 4   window [1..4]                      Frame 2 LOST (simulated)
ACK 2 received -> base = 2                        Frame 3 OUT OF ORDER (expected 2) -> discarded (ACK 2)
ACK 2 received, ACK 2 received (no progress)      Frame 4 OUT OF ORDER (expected 2) -> discarded (ACK 2)
TIMEOUT -> go back, resend from frame 2
SEND frame 2, 3, 4, 5  window [2..5]              frames 2.. accepted in order
...
All 10 frames acknowledged.
```
Run: `java GBNReceiver 6100 25 10` first, then `java GBNSender 127.0.0.1 6100 10 4`. Console version without network: `java GoBackN_console_simulation` (input `8 4 2` = frames, window, frame to lose).

## Wireshark demonstration
Filter `udp.port == 6100`. Show: a **burst of 4 DATA datagrams**; ACKs that repeat the same number (the gap); a pause of about 1 s (timeout); then the burst **starting again from the lost frame**.

## Conclusion
Go-Back-N improves the utilisation over stop-and-wait by pipelining. A lost frame makes the sender retransmit every frame from the lost one onward; the receiver only accepts frames in order.

## Viva — Questions and Answers
1. **What is the sender window in Go-Back-N?** The number of frames (N) that can be sent without receiving an ACK.
2. **What is the receiver window?** 1. The receiver accepts only the next expected frame.
3. **Maximum sender window for m-bit sequence numbers?** 2^m − 1.
4. **Why not 2^m?** The receiver could not tell a new frame 0 from a retransmitted old frame 0.
5. **What happens when a frame is lost?** The receiver discards the later frames and repeats its ACK; the sender times out and resends from the lost frame onward.
6. **What is a cumulative ACK?** ACK k means all frames before k arrived correctly.
7. **Why is it called Go-Back-N?** On error the sender goes back to the lost frame and resends it and all frames after it.
8. **Does the receiver need a buffer?** No, out-of-order frames are discarded.
9. **Main disadvantage?** Retransmits good frames too, which wastes bandwidth on lossy links.
10. **How many timers does the sender keep?** One (for the oldest unacknowledged frame).
11. **What is `base` and `next` in your program?** `base` = oldest unACKed frame; `next` = sequence number of the next new frame.
12. **Efficiency formula?** N / (1 + 2a) when N < 1 + 2a, otherwise 100 %.
13. **GBN vs stop-and-wait?** Stop-and-wait: window 1. GBN: window N, so the line is better used.
14. **GBN vs selective repeat?** GBN resends the whole window and the receiver has window 1; SR resends only the lost frame and the receiver buffers out-of-order frames.
15. **What does the ACK number mean in your program?** The next frame the receiver expects.

---
---

# EXPERIMENT 7 — SELECTIVE REPEAT OF THE SLIDING WINDOW PROTOCOL, PEER TO PEER (JAVA)

`Language: Java (UDP)`  `Sheet plan: 4 pages (theory 2½, pseudocode 1, output ½)`

## Aim
Write a program to simulate the Selective Repeat mode of the Sliding Window Protocol in peer-to-peer mode and demonstrate the captured packet traces in Wireshark.

## Theory

### 1. The idea
Go-Back-N wastes bandwidth by resending good frames. **Selective Repeat (SR)** retransmits **only the frame that was lost or damaged**. To do this both sides need a **window** and the receiver needs a **buffer**.

### 2. The rules
**Sender (window N):**
- Sends frames `base … base + N − 1`.
- Keeps **one timer per frame**.
- Marks a frame as **acknowledged** when its own ACK arrives. Moves `base` forward past all acknowledged frames.
- If frame k times out → resend **only frame k**.

**Receiver (window N):**
- Accepts **any frame inside its window**, even if out of order; stores it in a **buffer**.
- Sends an **individual ACK** for every correct frame (`ACK k`, not cumulative).
- Delivers frames to the application **in order**: as soon as the gap is filled, all buffered consecutive frames are delivered and the window slides.
- A frame it has already received (duplicate, because our ACK was lost) → discard it and **ACK again**.

### 3. Window size limit
For m-bit sequence numbers the window must be **at most 2^(m − 1)** (half the sequence space). Reason: with both windows larger than half, the receiver cannot tell whether a frame is a **new** frame or an **old retransmission** with the same number (for example m = 2, N = 3: frame "0" of the next cycle looks like the retransmitted old frame "0").

### 4. Time diagram (N = 4, frame 2 lost)
```
  SENDER                                         RECEIVER
  send 0 ─────────────────────────────────►   accept 0, deliver 0          ──► ACK 0
  send 1 ─────────────────────────────────►   accept 1, deliver 1          ──► ACK 1
  send 2 ───── X  (lost)
  send 3 ─────────────────────────────────►   BUFFER 3 (out of order)       ──► ACK 3
  ... timer of frame 2 expires ...
  resend ONLY 2 ──────────────────────────►   accept 2; deliver 2, 3 in order ──► ACK 2
```

### 5. Comparison

| | Stop-and-Wait | Go-Back-N | Selective Repeat |
|---|---|---|---|
| Sender window | 1 | N (≤ 2^m − 1) | N (≤ 2^(m−1)) |
| Receiver window | 1 | 1 | N |
| Receiver buffer | No | No | **Yes** |
| ACK type | per frame | **cumulative** | **individual** |
| Retransmission after loss | that frame | **all** frames from the lost one | **only** the lost frame |
| Timers at sender | 1 | 1 | **one per frame** |
| Efficiency on lossy link | low | medium | **highest** |
| Complexity | lowest | low | highest |

## Pseudocode (Java)

```
SENDER(receiverIP, port, totalFrames, N):
    acked[0..total-1] = false;  sentAt[0..total-1] = 0
    base = 0;  next = 0;  socket.setSoTimeout(100)                  // poll every 100 ms
    while base < totalFrames:
        while next < base + N and next < totalFrames:                // fill the window
            send "DATA|" + next + "|Message " + next;  sentAt[next] = now;  next = next + 1
        try:
            receive ACK k                                            // individual ACK
            acked[k] = true
            while base < totalFrames and acked[base]: base = base + 1      // slide window
        catch SocketTimeoutException: (nothing)
        for i = base to next - 1:                                    // check every frame's own timer
            if not acked[i] and now - sentAt[i] > 1000:
                print "TIMEOUT frame i -> resend ONLY frame i"
                send frame i;  sentAt[i] = now
    print "all frames acknowledged"

RECEIVER(port, lossPercent, totalFrames, N):
    buffer[0..total-1] = empty;  rcvBase = 0
    loop:
        receive frame (seq, data)
        if random < lossPercent: print "LOST (simulated)"; continue
        if seq is inside [rcvBase - N, rcvBase + N - 1]:
            if seq >= rcvBase and buffer[seq] is empty:
                buffer[seq] = data
                print "received" (+ "buffered, out of order" if seq != rcvBase)
            else: print "duplicate -> re-ACK"
            send "ACK|" + seq                                         // individual ACK
            while rcvBase < total and buffer[rcvBase] not empty:      // deliver in order
                deliver buffer[rcvBase];  rcvBase = rcvBase + 1
```

## Sample Output (real run: 10 frames, window 4, loss 20 %)
```
SEND frame 0,1,2,3 (sent)
ACK 0 received  -> window base = 1        SEND frame 4
ACK 1 received  -> window base = 2        SEND frame 5
ACK 2 received  -> window base = 3        SEND frame 6
ACK 6 received  -> window base = 3        (frame 3 is still missing; 6 is already ACKed individually)
TIMEOUT frame 3 -> resend ONLY frame 3
ACK 3 received  -> window base = 4
...                                        only the lost frames 4 and 5 are resent, one by one
ACK 4 received  -> window base = 8        (frames 5, 6, 7 were already buffered)
All 10 frames acknowledged.
```
Run: `java SRReceiver 6200 20 10 4` first (port, loss %, frames, window), then `java SRSender 127.0.0.1 6200 10 4`. Console version: `java SelectiveRepeat_console_simulation` (input `8 4 2`).

## Wireshark demonstration
Filter `udp.port == 6200`. Compare with Experiment 6: the retransmissions here are **single datagrams** (only the lost frame); ACK numbers are individual (for example ACK 6 arrives before ACK 3), the window base moves by jumps.

## Conclusion
Selective Repeat retransmits only the lost frames and the receiver buffers out-of-order frames, so it uses the channel better than Go-Back-N at the cost of a larger receiver buffer and a timer for every frame.

## Viva — Questions and Answers
1. **How is SR different from Go-Back-N?** SR resends only the lost frame; the receiver has a window and a buffer; ACKs are individual.
2. **What window size is allowed?** At most 2^(m−1) for m-bit sequence numbers.
3. **Why half the sequence space?** So that new frames and retransmitted old frames never have overlapping sequence numbers.
4. **Does the receiver need a buffer?** Yes, to hold out-of-order frames until the gap is filled.
5. **How many timers?** One per outstanding frame.
6. **What does the receiver do with an out-of-order frame?** Buffers it and sends an individual ACK for it.
7. **When does it deliver data to the application?** In order: as soon as the missing frame arrives it delivers all consecutive buffered frames.
8. **What happens to a duplicate frame?** It is discarded and ACKed again (our earlier ACK was probably lost).
9. **What is the drawback of SR?** More complex; more buffer memory and more timers.
10. **Which is more efficient on a noisy channel?** Selective Repeat.
11. **What is an individual (selective) ACK?** An ACK that confirms exactly one frame.
12. **What is the window base?** The oldest frame that is not yet acknowledged; it moves forward only when that frame is acknowledged.
13. **What did Wireshark show?** Single retransmitted datagrams, ACKs for out-of-order frames.
14. **Which protocol does TCP resemble?** TCP uses cumulative ACKs like GBN but modern TCP adds SACK, which is like selective repeat.
15. **What is the efficiency of SR when there is no loss?** The same as GBN: N / (1 + 2a), at most 100 %.

---
---

# EXPERIMENT 8 — DYNAMIC ROUTING DEPLOYMENT VIA SINGLE-AREA OSPFv2 (CISCO PACKET TRACER)

`Tool: Cisco Packet Tracer`  `Sheet plan: 4 pages (theory 2½, topology + commands 1½)`

## Aim
To deploy dynamic routing using single-area OSPFv2 on three routers in Cisco Packet Tracer.

## Theory

### 1. Routing basics
A **router** forwards packets by looking up the destination network in its **routing table**. The table can be filled **statically** (typed by the administrator) or **dynamically** by a **routing protocol** that lets routers share their knowledge and adapt to failures.

| | Distance vector (RIP) | Link state (OSPF) |
|---|---|---|
| Knowledge | Routes told by neighbours ("routing by rumour") | Complete map of the area |
| Metric | Hop count | Cost based on bandwidth |
| Algorithm | Bellman-Ford | Dijkstra (SPF) |
| Updates | Whole table every 30 s | Only changes, flooded when needed |
| Convergence | Slow | Fast |

### 2. What is OSPF?
**OSPF (Open Shortest Path First)** is an **interior gateway protocol** (inside one organisation / autonomous system), **link-state**, open standard (RFC 2328, OSPFv2 for IPv4). It runs directly over IP (**protocol number 89**), not over TCP/UDP.

How it works:
1. Every router discovers its **neighbours** by sending **Hello** packets (multicast **224.0.0.5**, every 10 s; neighbour declared dead after 40 s).
2. Neighbours exchange **LSAs** (Link State Advertisements) describing their links, and every router builds the same **LSDB** (Link State Database) = a complete map of the area.
3. Each router runs **Dijkstra's SPF algorithm** on the LSDB with itself as the root and creates the **shortest-path tree**; the best routes go into the routing table (marked **O**).
4. When a link changes, only that change is flooded and SPF is recalculated: **fast convergence**.

### 3. Important terms
- **Area:** a group of routers sharing one LSDB. **Area 0 = backbone**. A network with only area 0 is **single-area OSPF** (this experiment).
- **Router ID:** the unique name of a router: highest loopback IP, otherwise the highest active interface IP (or set manually).
- **Process ID** (`router ospf 1`): only local; it does **not** have to match between routers.
- **Cost** = 10⁸ / interface bandwidth (bps). FastEthernet = 1, Serial T1 (1.544 Mbps) = 64. The route cost is the sum of the costs of the outgoing interfaces.
- **Administrative distance** of OSPF = **110** (RIP = 120, static = 1, connected = 0).
- **Wildcard mask** = inverse of the subnet mask: /24 (255.255.255.0) → `0.0.0.255`; /30 (255.255.255.252) → `0.0.0.3`.
- **DR / BDR:** on a multi-access Ethernet segment routers elect a Designated Router and a Backup to reduce flooding (highest priority, then highest router ID). Not used on point-to-point serial links.

### 4. OSPF packet types
| Type | Name | Purpose |
|---|---|---|
| 1 | Hello | Discover and keep neighbours |
| 2 | DBD (Database Description) | Summary of the LSDB |
| 3 | LSR (Link State Request) | Ask for missing LSAs |
| 4 | LSU (Link State Update) | Carry the LSAs |
| 5 | LSAck | Acknowledge LSUs |

### 5. Neighbour states
```
 Down → Init → 2-Way → ExStart → Exchange → Loading → FULL
        (Hello   (bidirectional)  (master/slave)  (DBDs)   (LSR/LSU)   (databases identical)
         heard)
```
**FULL** means the two routers have synchronised databases.

### 6. Topology and addressing
```
 PC0 ┐                                                                            ┌ PC4
 PC1 ┴─ SW0 ─ Fa0/0 [Router0] Se2/0 ═══ 10.0.0.0/30 ═══ Se2/0 [Router1] Se3/0 ═══ 10.0.0.4/30 ═══ Se3/0 [Router2] Fa0/0 ─ SW2 ─┴ PC5
     192.168.1.0/24   .1            .1                .2 (DCE)           .5                  .6               .1   192.168.3.0/24
                                                         Fa0/0 192.168.2.1
                                                              │
                                                             SW1 ─┬─ PC2   192.168.2.0/24
                                                                  └─ PC3
```
| Device | Interface | IP address | Mask |
|---|---|---|---|
| Router0 | Fa0/0 | 192.168.1.1 | 255.255.255.0 |
| Router0 | Se2/0 | 10.0.0.1 | 255.255.255.252 |
| Router1 | Fa0/0 | 192.168.2.1 | 255.255.255.0 |
| Router1 | Se2/0 (DCE) | 10.0.0.2 | 255.255.255.252 |
| Router1 | Se3/0 (DCE) | 10.0.0.5 | 255.255.255.252 |
| Router2 | Fa0/0 | 192.168.3.1 | 255.255.255.0 |
| Router2 | Se3/0 | 10.0.0.6 | 255.255.255.252 |
| PC0 / PC1 | NIC | 192.168.1.2 / .3 | gateway 192.168.1.1 |
| PC2 / PC3 | NIC | 192.168.2.2 / .3 | gateway 192.168.2.1 |
| PC4 / PC5 | NIC | 192.168.3.2 / .3 | gateway 192.168.3.1 |

Cables: PC–switch and switch–router = copper straight-through; router–router = **serial DCE/DTE** (Router1 is the DCE end of both links, so it gets `clock rate 64000`).

## Commands

**Router0**
```
Router> enable
Router# configure terminal
Router(config)# no ip domain-lookup
Router(config)# interface fastEthernet0/0
Router(config-if)# ip address 192.168.1.1 255.255.255.0
Router(config-if)# no shutdown
Router(config-if)# exit
Router(config)# interface serial2/0
Router(config-if)# ip address 10.0.0.1 255.255.255.252
Router(config-if)# no shutdown
Router(config-if)# exit
Router(config)# router ospf 1
Router(config-router)# network 192.168.1.0 0.0.0.255 area 0
Router(config-router)# network 10.0.0.0 0.0.0.3 area 0
Router(config-router)# end
Router# write memory
```
**Router1** (DCE side: clock rate on both serial links)
```
interface fastEthernet0/0
 ip address 192.168.2.1 255.255.255.0
 no shutdown
interface serial2/0
 ip address 10.0.0.2 255.255.255.252
 clock rate 64000
 no shutdown
interface serial3/0
 ip address 10.0.0.5 255.255.255.252
 clock rate 64000
 no shutdown
router ospf 1
 network 192.168.2.0 0.0.0.255 area 0
 network 10.0.0.0 0.0.0.3 area 0
 network 10.0.0.4 0.0.0.3 area 0
```
**Router2**
```
interface fastEthernet0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
interface serial3/0
 ip address 10.0.0.6 255.255.255.252
 no shutdown
router ospf 1
 network 192.168.3.0 0.0.0.255 area 0
 network 10.0.0.4 0.0.0.3 area 0
```
Set each PC's IP, mask and gateway under **Desktop → IP Configuration**.

## Verification (screenshots)
```
Router1# show ip ospf neighbor     ! Router0 and Router2, state FULL
Router1# show ip route             ! C = connected, O = OSPF learned, e.g. O 192.168.3.0/24 [110/65] via 10.0.0.6
Router1# show ip protocols         ! "Routing Protocol is ospf 1", networks, AD 110
Router0# show ip ospf database     ! the LSDB (router LSAs of all three routers)
PC0> ping 192.168.2.3              ! PC in the second LAN
PC0> ping 192.168.3.2              ! PC in the third LAN, through two routers
```
The first ping may time out (ARP). Wait about 40 s after configuring, or press Fast Forward Time. In `[110/65]` the 110 is the administrative distance and 65 is the metric (64 for the serial link + 1 for the FastEthernet).
**If the serial link is down:** the clock rate is missing on the DCE end, or `no shutdown` was forgotten.

## Conclusion
Single-area OSPFv2 was configured on three routers; all routers became FULL neighbours, learned all networks dynamically, and the PCs in different LANs could ping each other.

## Viva — Questions and Answers
1. **What is OSPF?** An open-standard, link-state interior routing protocol that uses Dijkstra's SPF algorithm.
2. **Link-state vs distance-vector?** Link-state routers know the whole map and compute the best path; distance-vector routers only know what the neighbours tell them.
3. **Which algorithm does OSPF use?** Dijkstra (Shortest Path First).
4. **OSPF metric?** Cost = 10⁸ / bandwidth (bps) (reference bandwidth 100 Mbps).
5. **Administrative distance?** 110.
6. **What is area 0?** The backbone area; all other areas must connect to it. Single-area OSPF uses only area 0.
7. **Why a wildcard mask in the `network` command?** It tells which part of the address must match: 0 bits must match, 1 bits are ignored. It is the inverse of the subnet mask.
8. **Does the process ID have to match on all routers?** No, it is only locally significant.
9. **What are the Hello and Dead intervals?** 10 s and 40 s on broadcast and point-to-point links.
10. **What is the router ID?** The highest loopback IP, else the highest active interface IP, unless set manually.
11. **What are DR and BDR?** The designated and backup designated router on a multi-access segment; they reduce flooding. Not elected on point-to-point links.
12. **Name the OSPF packet types.** Hello, DBD, LSR, LSU, LSAck.
13. **What does FULL mean?** The two neighbours have synchronised link-state databases.
14. **What multicast addresses does OSPF use?** 224.0.0.5 (all OSPF routers), 224.0.0.6 (DRs).
15. **On which protocol does OSPF run?** Directly on IP, protocol number 89.
16. **What are the commands to check it?** `show ip ospf neighbor`, `show ip route`, `show ip protocols`, `show ip ospf database`.
17. **Why does the DCE side need `clock rate`?** The DCE end of a serial cable provides the clock that synchronises the link.
18. **What is an LSA?** Link State Advertisement: information about a router's links that is flooded to the area.
19. **Why is OSPF better than RIP in big networks?** No 15-hop limit, fast convergence, bandwidth-based metric, VLSM, updates only on change.

---
---

# EXPERIMENT 9 — DYNAMIC ROUTING DEPLOYMENT VIA RIP (CISCO PACKET TRACER)

`Tool: Cisco Packet Tracer`  `Sheet plan: 4 pages (theory 2½, topology + commands 1½)`

## Aim
To deploy dynamic routing using RIP (version 2) on three routers in Cisco Packet Tracer.

## Theory

### 1. What is RIP?
**RIP (Routing Information Protocol)** is the oldest dynamic routing protocol. It is a **distance-vector** interior protocol. The **metric is the hop count** (number of routers on the path). It runs over **UDP port 520**.

### 2. How RIP works
- Every router starts knowing only its **directly connected** networks (metric 0 / 1 hop).
- Every **30 seconds** it sends its **entire routing table** to its neighbours.
- A router that receives a route adds **1 hop**, and keeps the route with the **lowest hop count** (Bellman-Ford algorithm).
- **Maximum 15 hops.** A route with metric **16 means unreachable**. So RIP only suits small networks.
- Administrative distance of RIP = **120**.

```
   Router0 ───────── Router1 ───────── Router2         Router0's table:
   192.168.1.0       192.168.2.0        192.168.3.0     192.168.1.0  0 hops (connected)
                                                        192.168.2.0  1 hop  via Router1
                                                        192.168.3.0  2 hops via Router1
```

### 3. Timers
| Timer | Value | Meaning |
|---|---|---|
| Update | 30 s | How often the full table is sent |
| Invalid | 180 s | No update for this time → route marked invalid |
| Hold-down | 180 s | Ignore worse information about a failed route |
| Flush | 240 s | Route removed from the table |

### 4. Problems and cures
- **Count to infinity / routing loops:** after a failure, routers keep telling each other a bad route and the metric rises slowly. Cures: **maximum hop count 16**, **split horizon** (do not send a route back out of the interface it was learned on), **route poisoning** (advertise a failed route with metric 16), **hold-down timers**, **triggered updates**.
- **Slow convergence:** because of 30-s updates and timers.

### 5. RIPv1 vs RIPv2
| | RIPv1 | RIPv2 |
|---|---|---|
| Type | Classful | **Classless** |
| Subnet mask in updates | No | **Yes** (VLSM and CIDR work) |
| Sent to | Broadcast 255.255.255.255 | **Multicast 224.0.0.9** |
| Authentication | No | **Yes** |
| Auto-summary | Always | Can be turned off (`no auto-summary`) |

### 6. OSPF vs RIP
| | RIP | OSPF |
|---|---|---|
| Type | Distance vector | Link state |
| Metric | Hop count (max 15) | Cost (bandwidth) |
| Updates | Full table every 30 s | Changes only |
| Convergence | Slow | Fast |
| AD | 120 | 110 |
| Network size | Small | Large |
| Configuration | Easy | More complex |

### 7. Topology (the same as Experiment 8)
```
 PC0,PC1 ─ SW0 ─ [Router0] Se2/0 ═ 10.0.0.0/30 ═ Se2/0 [Router1] Se3/0 ═ 10.0.0.4/30 ═ Se3/0 [Router2] ─ SW2 ─ PC4,PC5
          192.168.1.0/24                          │ Fa0/0                                     192.168.3.0/24
                                              SW1 ─ PC2,PC3  (192.168.2.0/24)
```
The addresses and cables are the same as in Experiment 8 (use the same table; Router1 is the DCE end).

## Commands
**Router0**
```
Router> enable
Router# configure terminal
Router(config)# no ip domain-lookup
Router(config)# interface fastEthernet0/0
Router(config-if)# ip address 192.168.1.1 255.255.255.0
Router(config-if)# no shutdown
Router(config-if)# exit
Router(config)# interface serial2/0
Router(config-if)# ip address 10.0.0.1 255.255.255.252
Router(config-if)# no shutdown
Router(config-if)# exit
Router(config)# router rip
Router(config-router)# version 2
Router(config-router)# no auto-summary
Router(config-router)# network 192.168.1.0
Router(config-router)# network 10.0.0.0
Router(config-router)# end
Router# write memory
```
**Router1:** the same interface lines as Experiment 8 (with `clock rate 64000` on both serial interfaces), then
```
router rip
 version 2
 no auto-summary
 network 192.168.2.0
 network 10.0.0.0
```
**Router2:** the same interface lines as Experiment 8, then
```
router rip
 version 2
 no auto-summary
 network 192.168.3.0
 network 10.0.0.0
```
(RIP `network` commands take **classful** network addresses, no wildcard mask. If OSPF was configured before, remove it: `no router ospf 1`.)

## Verification (screenshots)
```
Router0# show ip route             ! R 192.168.3.0/24 [120/2] via 10.0.0.2   (120 = AD, 2 = hop count)
Router0# show ip protocols         ! Routing Protocol is "rip", version 2, update every 30 s, networks listed
Router1# show ip rip database      ! every learned network with its hop count
Router1# debug ip rip              ! shows the 30-second updates   (stop with:  undebug all)
PC0> ping 192.168.3.2              ! PC in the third LAN
```
Wait 30–60 s (or Fast Forward Time) for the first updates.

## Conclusion
RIPv2 was configured on the three routers; each learned the networks of the other LANs by periodic updates, shown as `R` routes, and the PCs could communicate across the routers.

## Viva — Questions and Answers
1. **What is RIP?** A distance-vector interior routing protocol that uses hop count as the metric.
2. **Maximum hop count?** 15; 16 means unreachable.
3. **Update interval?** 30 seconds (the full routing table).
4. **Which algorithm?** Bellman-Ford.
5. **Which transport protocol and port?** UDP port 520.
6. **Administrative distance?** 120.
7. **RIPv1 vs RIPv2?** v1: classful, broadcast, no authentication. v2: classless (VLSM), multicast 224.0.0.9, authentication.
8. **What does `no auto-summary` do?** Stops RIP summarising networks to the classful boundary, so all subnets are advertised separately.
9. **What is the count-to-infinity problem?** Routers keep increasing the metric of a dead route by listening to each other; limited by max 16 and cured by split horizon, poisoning and hold-down.
10. **What is split horizon?** A router does not advertise a route back out of the interface through which it learned it.
11. **What is route poisoning?** Advertising a failed route with metric 16.
12. **Name the RIP timers.** Update 30, invalid 180, hold-down 180, flush 240 seconds.
13. **Why does the `network` command in RIP have no wildcard mask?** RIP uses classful network numbers to decide which interfaces take part.
14. **Which commands verify RIP?** `show ip route`, `show ip protocols`, `show ip rip database`, `debug ip rip`.
15. **What does `R 192.168.3.0/24 [120/2]` mean?** Learned by RIP, AD 120, 2 hops away.
16. **RIP vs OSPF?** RIP: hop count, small networks, slow convergence. OSPF: cost-based, large networks, fast convergence.
17. **Why does RIP have a hop limit?** To stop routing loops from continuing forever.

---
---

# EXPERIMENT 10 — TCP BERKELEY SOCKETS: (a) SAY HELLO TO EACH OTHER, (b) FILE TRANSFER (JAVA)

`Language: Java (TCP)`  `Sheet plan: 3 pages`

## Aim
Write a program using TCP Berkeley socket primitives for a wired/wireless network to (a) say hello to each other and (b) transfer a file, and show the captured packets in Wireshark in peer-to-peer mode.

## Theory
**Socket** = an end point of communication (IP address + port). **Berkeley sockets** are the standard API (from BSD Unix) for network programs. **TCP** gives a **connection-oriented, reliable, ordered byte stream**: connection set-up, sequence numbers, ACKs, retransmission, flow and congestion control.

### Socket primitives and their Java equivalents
| Primitive | Meaning | Java |
|---|---|---|
| `socket()` | create an end point | part of `new ServerSocket(port)` / `new Socket(...)` |
| `bind()` | attach to a local IP and port | `new ServerSocket(port)` |
| `listen()` | wait for connections | `new ServerSocket(port)` |
| `accept()` | take the next client connection | `serverSocket.accept()` |
| `connect()` | client opens the connection | `new Socket(serverIP, port)` |
| `send()` / `recv()` | exchange data | `OutputStream.write` / `InputStream.read` (here `DataOutputStream` / `DataInputStream`) |
| `close()` | end the connection | `socket.close()` |

### Call sequence
```
   SERVER                                       CLIENT
   socket, bind, listen
   accept()  ◄── waits ──┐                      socket
                         └──── SYN ──────────── connect()
             ─────────── SYN + ACK ──────────►
             ◄────────── ACK ─────────────────              (three-way handshake)
   recv()  ◄──────────── data ─────────────── send()
   send()  ───────────── reply ─────────────► recv()
   close() ◄──── FIN / ACK / FIN / ACK ────► close()          (connection close)
```

### Message format (my program)
The TCP is a **byte stream with no message boundaries**, so the sender writes a fixed-order record:
- Hello: `int choice (1)`, `UTF message` → server replies `UTF` text.
- File: `int choice (2)`, `UTF file name`, `long file size`, then the **raw bytes** in 4096-byte chunks. The receiver reads exactly `size` bytes (this is how it knows where the file ends) and replies with a confirmation.

## Pseudocode
```
SERVER:
    ss = new ServerSocket(5000);  s = ss.accept()
    in = DataInputStream(s);  out = DataOutputStream(s)
    loop:
        choice = in.readInt()
        if choice == 1:                                   // hello
            msg = in.readUTF();  print "Client says: " + msg
            out.writeUTF("Hello Client! Message received by Server.")
        if choice == 2:                                   // file
            name = in.readUTF();  size = in.readLong()
            open file "received_" + name
            received = 0
            while received < size:
                n = in.read(buffer, 0, min(4096, size - received));  write buffer[0..n] to file;  received += n
            out.writeUTF("File received successfully by Server.")
        if choice == 5: break

CLIENT:
    s = new Socket(serverIP, 5000)
    menu: 1 hello:  out.writeInt(1); out.writeUTF("Hello Server"); print in.readUTF()
          2 file :  out.writeInt(2); out.writeUTF(fileName); out.writeLong(fileLength)
                    read the file in 4096-byte chunks and out.write each chunk;  print in.readUTF()
          5 exit :  out.writeInt(5); close
```
Run: terminal 1 `java TCPServer`; terminal 2 `java TCPClient` (menu 1 = hello, 2 = file). Two PCs: put the server's IP in the client.

## Wireshark
Filter `tcp.port == 5000` (use Npcap Loopback on one PC). Screenshots: SYN / SYN-ACK / ACK; the PSH-ACK packets (Follow → TCP Stream shows the hello text and the file content); FIN-ACK close. (Fiddler shows only HTTP; use Wireshark for raw TCP.)

## Conclusion
Hello messages and a file were exchanged using TCP socket primitives; the handshake, data transfer and connection close were seen in Wireshark.

## Viva — Questions and Answers
1. **What is a socket?** An end point of communication, identified by IP address and port number.
2. **Server-side order of calls?** socket → bind → listen → accept → recv/send → close.
3. **Client-side order?** socket → connect → send/recv → close.
4. **What does `accept()` return?** A new connected socket for that client; the listening socket keeps waiting.
5. **Why is TCP called reliable?** Sequence numbers, ACKs, retransmission, checksum, flow control.
6. **Explain the three-way handshake.** SYN → SYN-ACK → ACK; it synchronises sequence numbers.
7. **How does the receiver know where the file ends?** The sender first sends the file size; the receiver reads exactly that many bytes (TCP has no message boundaries).
8. **Why 4096-byte chunks?** A convenient buffer size; the file is never loaded fully into memory.
9. **How is the connection closed?** FIN, ACK, FIN, ACK (four-way close).
10. **Which port did you use?** 5000 (ports 0–1023 are well-known and need privileges).
11. **TCP vs UDP?** TCP: connection-oriented, reliable, ordered. UDP: connectionless, no guarantee, faster.
12. **What did Wireshark show?** The handshake, data in PSH-ACK segments, and the FIN close.

---
---

# EXPERIMENT 11 — TCP CALCULATOR: (a) ARITHMETIC, (b) TRIGONOMETRY (JAVA)

`Language: Java (TCP)`  `Sheet plan: 3 pages`

## Aim
Write a TCP client-server calculator for (a) arithmetic and (b) trigonometric operations and show the captured packets in Wireshark.

## Theory
**Client-server model:** the **client** sends a request, the **server** processes it and returns the result. Here the calculation is done by the server; the client only reads the user's input and shows the answer. This is a **request/response** protocol over a TCP connection.

**My application protocol** (one text line per message):
```
 CLIENT ──►  "ADD 12 5"          SERVER ──►  "17"
 CLIENT ──►  "SIN 30"            SERVER ──►  "0.5"
 CLIENT ──►  "DIV 5 0"           SERVER ──►  "ERROR: division by zero"
```
- (a) Arithmetic: `ADD SUB MUL DIV MOD POW`.
- (b) Trigonometry: `SIN COS TAN ASIN ACOS ATAN`. The user enters **degrees**; the server converts to radians (`radians = degrees × π / 180`) because `Math.sin` works in radians. Inverse functions return degrees.
- Errors: division by zero, `tan 90°` (undefined), `asin/acos` of a value outside [−1, 1] → the server sends `ERROR: …` and stays alive.

## Pseudocode
```
SERVER(port):
    ss = new ServerSocket(port)
    loop:                                            // serves clients one after another
        s = ss.accept();  in = reader(s);  out = writer(s)
        while (line = in.readLine()) != null:
            parts = split line by space;  op = parts[0]
            try:
                switch op:
                    ADD: r = a + b      SUB: r = a - b      MUL: r = a * b
                    DIV: if b == 0 error else r = a / b      MOD: r = a % b      POW: r = Math.pow(a, b)
                    SIN: r = Math.sin(toRadians(a))   COS, TAN the same
                    ASIN: r = toDegrees(Math.asin(a))  ACOS, ATAN the same
                out.println(r rounded to 6 decimals)
            catch: out.println("ERROR: " + reason)

CLIENT(ip, port):
    s = new Socket(ip, port)
    loop: print menu (1 arithmetic, 2 trigonometry, 0 exit)
          read the operation and the numbers from the user
          out.println(op + " " + a + " " + b);  print "Result: " + in.readLine()
```
Run: `java CalcServer 5100`, then `java CalcClient 127.0.0.1 5100`.

## Sample Output
```
Menu: 1  Operation: ADD  12 5      Result: 17
Menu: 2  Operation: SIN  30        Result: 0.5
Menu: 2  Operation: TAN  90        Result: ERROR: tan undefined
```

## Wireshark
Filter `tcp.port == 5100`; Follow → TCP Stream shows each request line and its reply line in order.

## Conclusion
A TCP calculator server performed arithmetic and trigonometric operations for a client; requests and replies were visible in the Wireshark capture.

## Viva — Questions and Answers
1. **What is the client-server model?** The client requests a service; the server provides it and waits for requests.
2. **Why do the calculation on the server?** To show a service; the client stays simple. The same server can serve many clients.
3. **What format does the request use?** One text line: operation, then operands (`ADD 12 5`).
4. **Why convert degrees to radians?** `Math.sin`, `Math.cos`, `Math.tan` work in radians: rad = deg × π / 180.
5. **How do you handle divide by zero and tan 90°?** The server catches them and returns `ERROR: …`; the connection stays open.
6. **Is your server concurrent?** It serves one client at a time. (Experiment 18 uses one thread per client.)
7. **Why did you choose TCP?** The request and the result must arrive correctly and in order.
8. **What is a protocol?** The agreed rules for the format and order of messages between client and server.
9. **What did you see in Wireshark?** The handshake, request text segments, reply segments and the FIN close.
10. **What is `readLine()` waiting for?** The newline character that ends each message; TCP has no message boundaries of its own.

---
---

# EXPERIMENT 12 — TCP FILE TRANSFER: (a) AUDIO FILE, (b) VIDEO FILE (JAVA)

`Language: Java (TCP)`  `Sheet plan: 3 pages`

## Aim
Write a TCP socket program to transfer (a) an audio file and (b) a video file between two machines and show the captured packets in Wireshark.

## Theory
Audio and video files are **binary** files, so they must be sent as **raw bytes** (never as text), exactly as stored. TCP guarantees the bytes arrive complete and in order, so the received file is identical to the original.

| Type | Examples | Notes |
|---|---|---|
| Audio | WAV (uncompressed PCM), MP3 (lossy compressed) | Played after transfer; WAV is large |
| Video | MP4 (container with H.264 video + AAC audio) | Large files, so send in chunks |

**Protocol used:**
```
 CLIENT                                            SERVER
 writeUTF(file name)   ─────────────────────────►  readUTF
 writeLong(file size)  ─────────────────────────►  readLong
 raw bytes, 4096 at a time ─────────────────────►  read exactly "size" bytes, write to received/received_<name>
                       ◄─────────────────────────  "OK <bytes received>"
```
**Why send the size first?** TCP is a byte stream; the receiver needs to know when the file ends.
**Why chunks?** A large video does not fit comfortably in memory and TCP splits the data into segments anyway (about 1460 bytes of data each on Ethernet; MSS = MTU 1500 − 40 bytes of headers).

## Pseudocode
```
CLIENT(file, ip, port):
    f = open file;  s = new Socket(ip, port)
    out.writeUTF(name of f);  out.writeLong(length of f)
    buffer = new byte[4096]
    while (n = f.read(buffer)) != -1: out.write(buffer, 0, n)
    out.flush();  print "Server says: " + in.readUTF()

SERVER(port):
    ss = new ServerSocket(port);  loop: s = ss.accept()
        name = in.readUTF();  size = in.readLong()
        open "received/received_" + name
        remaining = size
        while remaining > 0:
            n = in.read(buffer, 0, min(4096, remaining));  write buffer[0..n] to the file;  remaining -= n
        out.writeUTF("OK " + size);  print "Saved ... COMPLETE"
```
Run: `java FileServer 5200`; `java FileClient files/sample.wav 127.0.0.1 5200` (audio, also `sample.mp3`); `java FileClient files/sample.mp4 127.0.0.1 5200` (video).

## Sample Output
```
Receiving sample.wav (16078 bytes) from /127.0.0.1
Saved received/received_sample.wav  (16078 bytes)  COMPLETE
Receiving sample.mp4 (14334 bytes) ...  Saved ... COMPLETE
```
Proof: play the received audio/video; or compare sizes / checksums with the originals.

## Wireshark
Filter `tcp.port == 5200`. Screenshots: handshake, many data segments (`tcp.len > 0`), FIN. Statistics → Conversations → TCP shows the bytes transferred (file size plus a few bytes).

## Conclusion
Audio and video files were transferred over TCP and were identical to the originals, showing that TCP delivers a complete, ordered byte stream.

## Viva — Questions and Answers
1. **Why send binary files as bytes?** Text conversion would change or corrupt the data.
2. **How does the server know when the file ends?** From the file size sent at the start.
3. **What is MSS and MTU?** MTU = largest frame payload on the link (1500 B on Ethernet). MSS = largest TCP data per segment (≈ 1460 B).
4. **Why is TCP good for file transfer?** Reliable, ordered, no lost or reordered data.
5. **How do you verify the transfer?** Same file size, play the file, or compare checksums.
6. **WAV vs MP3?** WAV is uncompressed (large); MP3 is lossy compressed (small).
7. **What is MP4?** A container format that holds compressed video (H.264) and audio (AAC).
8. **What is the role of the buffer?** Reads and writes the file in blocks so big files do not need big memory.
9. **What flow control does TCP use?** The sliding window advertised by the receiver (window size field).
10. **Which Wireshark filter shows only data segments?** `tcp.len > 0`.

---
---

# EXPERIMENT 13 — UDP FILE TRANSFER (SCRIPT, TEXT, AUDIO, VIDEO) (JAVA)

`Language: Java (UDP)`  `Sheet plan: 3 pages`

## Aim
Write a program using UDP Berkeley sockets to transfer files (a script, a text, an audio and a video file, one each) between two machines and show the captured packets in Wireshark.

## Theory
**UDP (User Datagram Protocol)** is **connectionless** and **unreliable**: no handshake, no ACK, no retransmission, no ordering, no flow control. It just sends independent **datagrams**. Header is only **8 bytes**: source port, destination port, length, checksum.

| | TCP | UDP |
|---|---|---|
| Connection | Yes (handshake) | No |
| Reliability / order | Guaranteed | Not guaranteed |
| Header | 20 B+ | 8 B |
| Speed / overhead | Slower | Faster, light |
| Used for | Web, e-mail, files | DNS, video calls, streaming, games |

**UDP primitives:** no `listen/accept/connect`. The server does `socket + bind` then `recvfrom()`; the client does `socket + sendto()`. Java: `DatagramSocket` and `DatagramPacket`.

**My protocol** (everything in port 5000, datagram size 1024 bytes):
```
 SENDER                                           RECEIVER (receive-first)
 datagram 1: file name  ──────────────────────►   create received/received_<name>
 datagram 2..n: 1024-byte pieces of the file ──►  write each piece to the file
 last piece shorter than 1024 bytes ───────────►  a datagram < 1024 B means "end of file"
 (if the size is an exact multiple of 1024, an empty datagram is sent as the end marker)
```
Packets = ceil(file size / 1024) + 1 (the name). **Limitation:** if a datagram is lost (easy on Wi-Fi) the file is corrupt, so compare the sizes after the transfer.

## Pseudocode
```
SEND(receiverIP, path):
    socket = new DatagramSocket()
    send datagram containing the file name to receiverIP:5000
    while (n = file.read(buffer[1024])) != -1:
        send datagram(buffer, n) to receiverIP:5000
    if fileLength % 1024 == 0: send an empty datagram           // end marker
    close

RECEIVE():
    socket = new DatagramSocket(5000)
    receive datagram -> file name;  create output file
    loop:
        receive datagram p
        write p.getData()[0 .. p.getLength()] to the file
        if p.getLength() < 1024: break                           // last packet
    close file and socket
```
Run: receiver machine first: `java UDPFilePeer` → choice 2 (waiting). Sender: `java UDPFilePeer` → choice 1 → receiver IP → file path (script `files/program.java`, text `files/sample.txt`, audio `files/sample.mp3`, video `files/sample.mp4`).

## Wireshark
Filter `udp.port == 5000`. You see **only datagrams**: no SYN/FIN. Count = file size / 1024 + 1.

## Conclusion
Files of four types were transferred using UDP datagrams. UDP is fast and simple but gives no delivery guarantee.

## Viva — Questions and Answers
1. **What is UDP?** A connectionless, unreliable transport protocol that sends independent datagrams.
2. **UDP header fields?** Source port, destination port, length, checksum (8 bytes).
3. **Is the file always received correctly?** No, UDP may lose, duplicate or reorder datagrams; on a LAN usually fine.
4. **How do you detect the end of the file?** A datagram shorter than 1024 bytes (or an empty datagram).
5. **How can UDP be made reliable?** Add sequence numbers, ACKs, timers and retransmission at the application (as in Experiments 5–7).
6. **Why no `accept()`/`connect()` in UDP?** There is no connection.
7. **Maximum UDP datagram?** 65,535 bytes total (65,507 bytes of data over IPv4).
8. **Which applications use UDP?** DNS, DHCP, VoIP, video streaming, online games, TFTP.
9. **Why 1024-byte pieces?** Smaller than the MTU, so the IP layer does not fragment them.
10. **What does Wireshark show differently from TCP?** Only datagrams; no handshake, no ACKs, no FIN.
11. **What is a datagram?** A self-contained packet that carries its own addressing and is delivered independently.

---
---

# EXPERIMENT 14 — ANALYSIS OF ETHERNET, IP, TCP AND UDP PACKET FORMATS USING WIRESHARK (WIRED AND WIRELESS)

`Tool: Wireshark`  `Sheet plan: 4 pages (header diagrams)`  — no program needed

## Aim
To analyse the packet formats of Ethernet, IP, TCP and UDP captured with Wireshark in peer-to-peer mode for wired and wireless networks.

## Theory

### 1. Encapsulation
Each layer adds its own header to the data from the layer above:
```
 Application data
 [ TCP / UDP header | data ]                     TRANSPORT  → segment / datagram
 [ IP header | TCP/UDP header | data ]           NETWORK    → packet
 [ Ethernet header | IP … | data | FCS ]         DATA LINK  → frame
```

### 2. Ethernet II frame
```
 ┌──────────┬─────┬────────────┬────────────┬──────────┬──────────────────┬─────────┐
 │ Preamble │ SFD │ Dest MAC   │ Source MAC │ EtherType│ Payload          │ FCS     │
 │  7 B     │ 1 B │   6 B      │   6 B      │   2 B    │ 46 – 1500 B      │ 4 B     │
 └──────────┴─────┴────────────┴────────────┴──────────┴──────────────────┴─────────┘
   (Wireshark does not show preamble and FCS)  Header = 14 B.  Frame 64 – 1518 B.
```
EtherType: **0x0800 IPv4**, 0x0806 ARP, 0x86DD IPv6. Broadcast MAC = `ff:ff:ff:ff:ff:ff`.

### 3. IPv4 header (20 bytes minimum)
```
  0        4        8              16     19                  31
 ┌────────┬────────┬───────────────┬──────────────────────────────┐
 │Version │  IHL   │  DSCP / ToS   │         Total length          │
 ├────────┴────────┴───────────────┼───────┬──────────────────────┤
 │        Identification            │ Flags │   Fragment offset     │
 ├──────────────────┬───────────────┼───────┴──────────────────────┤
 │       TTL        │   Protocol    │        Header checksum        │
 ├──────────────────┴───────────────┴──────────────────────────────┤
 │                       Source IP address                          │
 ├─────────────────────────────────────────────────────────────────┤
 │                     Destination IP address                       │
 └─────────────────────────────────────────────────────────────────┘
```
Version = 4. **IHL** = header length in 32-bit words (5 → 20 B). **Flags:** DF (don't fragment), MF (more fragments). **TTL** decreases at every router. **Protocol:** 1 ICMP, 6 TCP, 17 UDP, 89 OSPF.

### 4. TCP header (20 bytes minimum)
```
 ┌───────────────────────────────┬───────────────────────────────┐
 │        Source port (16)        │      Destination port (16)     │
 ├───────────────────────────────┴───────────────────────────────┤
 │                      Sequence number (32)                      │
 ├───────────────────────────────────────────────────────────────┤
 │                  Acknowledgement number (32)                   │
 ├────────┬──────────┬───────────────┬───────────────────────────┤
 │ Offset │ Reserved │ Flags (U A P R S F) │      Window size (16)   │
 ├────────┴──────────┴───────────────┼───────────────────────────┤
 │          Checksum (16)             │     Urgent pointer (16)    │
 └───────────────────────────────────┴───────────────────────────┘
```
**Data offset** = header length in words. **Flags:** SYN (connect), ACK, PSH (push data), FIN (close), RST (reset), URG. **Window** = flow control.

### 5. UDP header (8 bytes)
```
 ┌─────────────────────┬─────────────────────┐
 │  Source port (16)   │ Destination port (16)│
 ├─────────────────────┼─────────────────────┤
 │     Length (16)     │    Checksum (16)    │
 └─────────────────────┴─────────────────────┘
```

### 6. Wired vs wireless
- **Wired:** capture on the **Ethernet** adapter; frames are Ethernet II (as above).
- **Wireless:** capture on the **Wi-Fi** adapter. The real 802.11 frame has a different header (frame control, up to **4 addresses**, sequence control, duration, and it is acknowledged at the MAC level). Windows drivers normally show the Wi-Fi traffic as an Ethernet II frame, so the layer-3 and layer-4 headers look identical. The extra wireless fields appear only in **monitor mode**.
- Loopback capture shows a 4-byte Null/Loopback header instead of Ethernet.

## Procedure
1. Connect two PCs (LAN cable or the same Wi-Fi). 2. Start Wireshark on the correct adapter. 3. Generate traffic: `ping`, and the TCP (Exp. 10) and UDP (Exp. 13) programs. 4. Stop capture, save it. 5. Pick one packet of each type, expand the layers in the packet-details pane and **write down every field**.

| Layer | Fields to note |
|---|---|
| Ethernet II | Destination MAC, Source MAC, EtherType (0x0800) |
| IPv4 | Version, IHL, Total length, Identification, Flags, TTL, Protocol, Header checksum, Source IP, Destination IP |
| TCP | Source port, Destination port, Sequence no., Ack no., Header length, Flags, Window, Checksum |
| UDP | Source port, Destination port, Length, Checksum |

**Useful filters:** `eth`, `ip.addr == 192.168.1.10`, `tcp`, `udp`, `tcp.port == 5000`, `tcp.flags.syn == 1`, `icmp`, `dns`.

## Conclusion
The Ethernet, IP, TCP and UDP headers of captured packets were analysed field by field; the headers are the same on wired and wireless networks at layers 3 and 4.

## Viva — Questions and Answers
1. **Ethernet header size?** 14 bytes (6 + 6 + 2). With the 4-byte FCS the trailer makes 18 bytes of overhead.
2. **What does EtherType 0x0800 mean?** The payload is an IPv4 packet.
3. **IPv4 header size and what is IHL?** 20 bytes minimum; IHL is the length in 32-bit words (5 = 20 B).
4. **What is TTL for?** Stops packets looping forever; each router subtracts 1; at 0 the packet is discarded.
5. **Protocol numbers?** ICMP 1, TCP 6, UDP 17.
6. **Which TCP flags make the handshake?** SYN, SYN-ACK, ACK.
7. **What are the sequence and acknowledgement numbers?** Byte positions: sequence = number of the first byte sent; ACK = next byte expected.
8. **UDP header fields?** Source port, destination port, length, checksum.
9. **What is the MTU?** 1500 bytes on Ethernet: the largest payload of a frame.
10. **Why does the capture on one PC show a loopback header?** The Npcap Loopback adapter has no Ethernet header; capture the real adapter to see MAC addresses.
11. **How does an 802.11 frame differ?** More fields (frame control, up to 4 addresses, sequence control) and MAC-level ACKs.
12. **What is the DF flag?** Don't Fragment; if the packet is too big a router drops it and sends an ICMP error.
13. **What is a checksum for?** Detecting corruption in the header (IP) or header plus data (TCP/UDP).
14. **What does the broadcast MAC look like?** ff:ff:ff:ff:ff:ff.

---
---

# EXPERIMENT 15 — SUBNETTING AND TESTING IP ADDRESSING SCHEMES (CISCO PACKET TRACER)

`Tool: Cisco Packet Tracer`  `Sheet plan: 4 pages (theory + worked tables 2, topology + commands 2)`

## Aim
To implement subnetting and test the IP addressing scheme using Cisco Packet Tracer.

## Theory

### 1. IPv4 addressing
A 32-bit address in dotted decimal. It has a **network part** and a **host part**; the **subnet mask** (or CIDR prefix `/n`) shows where the split is. Mask 255.255.255.0 = **/24** (24 network bits, 8 host bits).

| Class | First octet | Default mask |
|---|---|---|
| A | 1 – 126 | 255.0.0.0 (/8) |
| B | 128 – 191 | 255.255.0.0 (/16) |
| C | 192 – 223 | 255.255.255.0 (/24) |
Private ranges: 10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16.

### 2. Subnetting
**Subnetting** divides one network into smaller subnets by **borrowing host bits**. Reasons: less broadcast traffic, better security, efficient use of addresses, easier management.

**Formulas** (s = borrowed bits, h = host bits left):
- Number of subnets = **2^s**
- Hosts per subnet = **2^h − 2** (network address and broadcast address are not usable)
- Block size (increment) = 256 − the interesting octet of the mask.

### 3. Worked example 1 — FLSM (equal sizes)
Divide **192.168.10.0/24 into 4 subnets**. Borrow 2 bits → /26, mask **255.255.255.192**, block size 64, hosts = 2⁶ − 2 = **62**.

| Subnet | Network | First host | Last host | Broadcast |
|---|---|---|---|---|
| 1 | 192.168.10.0/26 | .1 | .62 | .63 |
| 2 | 192.168.10.64/26 | .65 | .126 | .127 |
| 3 | 192.168.10.128/26 | .129 | .190 | .191 |
| 4 | 192.168.10.192/26 | .193 | .254 | .255 |

### 4. Worked example 2 — VLSM (different sizes, my lab design)
**VLSM** gives each subnet the size it needs: **largest first**. Network 192.168.1.0/24: LAN1 needs 100 hosts, LAN2 50 hosts, router link 2 hosts.

| Subnet | Needs | Prefix / mask | Network | Usable range | Broadcast |
|---|---|---|---|---|---|
| LAN1 | 100 | /25 255.255.255.128 | 192.168.1.0 | .1 – .126 | .127 |
| LAN2 | 50 | /26 255.255.255.192 | 192.168.1.128 | .129 – .190 | .191 |
| Link | 2 | /30 255.255.255.252 | 192.168.1.192 | .193 – .194 | .195 |

### 5. Topology
```
 PC1,PC2 ── Switch1 ── Fa0/0 [R1] Fa0/1 ═ 192.168.1.192/30 ═ Fa0/1 [R2] Fa0/0 ── Switch2 ── PC3,PC4
 192.168.1.0/25         .1          .193                        .194         .129          192.168.1.128/26
```
Cables: PC–switch and router–switch = copper straight-through; router–router = copper **cross-over**.

| Device | Interface | IP | Mask | Gateway |
|---|---|---|---|---|
| R1 | Fa0/0 | 192.168.1.1 | 255.255.255.128 | – |
| R1 | Fa0/1 | 192.168.1.193 | 255.255.255.252 | – |
| R2 | Fa0/1 | 192.168.1.194 | 255.255.255.252 | – |
| R2 | Fa0/0 | 192.168.1.129 | 255.255.255.192 | – |
| PC1 / PC2 | NIC | 192.168.1.2 / .3 | 255.255.255.128 | 192.168.1.1 |
| PC3 / PC4 | NIC | 192.168.1.130 / .131 | 255.255.255.192 | 192.168.1.129 |

## Commands
```
R1:                                              R2:
Router> enable                                   Router> enable
Router# configure terminal                       Router# configure terminal
Router(config)# hostname R1                      Router(config)# hostname R2
R1(config)# interface fastEthernet0/0            R2(config)# interface fastEthernet0/0
R1(config-if)# ip address 192.168.1.1 255.255.255.128    R2(config-if)# ip address 192.168.1.129 255.255.255.192
R1(config-if)# no shutdown                       R2(config-if)# no shutdown
R1(config-if)# exit                              R2(config-if)# exit
R1(config)# interface fastEthernet0/1            R2(config)# interface fastEthernet0/1
R1(config-if)# ip address 192.168.1.193 255.255.255.252  R2(config-if)# ip address 192.168.1.194 255.255.255.252
R1(config-if)# no shutdown                       R2(config-if)# no shutdown
R1(config-if)# exit                              R2(config-if)# exit
R1(config)# ip route 192.168.1.128 255.255.255.192 192.168.1.194     R2(config)# ip route 192.168.1.0 255.255.255.128 192.168.1.193
R1(config)# end                                  R2(config)# end
R1# write memory                                 R2# write memory
```
(The static routes tell each router where the other LAN is. PC IPs: Desktop → IP Configuration.)

## Tests (screenshots)
1. Same subnet: `PC1> ping 192.168.1.3` → replies.
2. Across subnets: `PC1> ping 192.168.1.130` → replies (first ping may time out: ARP).
3. `R1# show ip route` → `C 192.168.1.0/25`, `C 192.168.1.192/30`, `S 192.168.1.128/26 via 192.168.1.194`.
4. `R1# show ip interface brief` → both interfaces up/up.
5. Prove the mask matters: give PC3 the wrong mask 255.255.255.128 → communication fails; restore it.

## Conclusion
The network was divided into subnets of suitable sizes (VLSM); addresses were assigned, static routes were added and connectivity inside and between the subnets was verified.

## Viva — Questions and Answers
1. **What is subnetting?** Dividing a network into smaller subnetworks by borrowing host bits.
2. **Why subnet?** Smaller broadcast domains, better security and performance, less waste of addresses.
3. **Hosts per subnet formula?** 2^h − 2.
4. **Why minus 2?** One address is the network address, one is the broadcast address.
5. **What is a subnet mask?** A 32-bit number whose 1 bits mark the network part.
6. **What is CIDR?** Classless addressing with prefix length notation, such as /26.
7. **What is FLSM vs VLSM?** FLSM: all subnets the same size. VLSM: each subnet sized to its need (allocate the largest first).
8. **Mask for /26?** 255.255.255.192; block size 64; 62 hosts.
9. **How many hosts does a /30 have?** 2; used on router-to-router links.
10. **Broadcast address of 192.168.1.128/26?** 192.168.1.191.
11. **Why are static routes needed here?** The router only knows its directly connected networks.
12. **What is the default gateway?** The router interface a host uses to leave its subnet.
13. **Why the cross-over cable between routers?** Both ends are the same type of device.
14. **Private IP ranges?** 10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16.

---
---

# EXPERIMENT 16 — DNS LOOKUP (IP ⇄ URL) (JAVA)

`Language: Java`  `Sheet plan: 3 pages`

## Aim
Write a program for DNS lookup: given an IP address it returns the URL (host name), and given a URL it returns the IP address.

## Theory
**DNS (Domain Name System)** is the Internet's phone book: it translates human names (`www.google.com`) to IP addresses and back. It is a **distributed, hierarchical database**.

```
                       . (root)
          ┌──────────┬────┴─────┬───────────┐
         com        org        in          net            ← top-level domains (TLD)
          │
        google                                           ← second-level domain
          │
        www                                              ← host      www.google.com.
```
**Name resolution:** the PC asks its **resolver** (DNS server of the ISP / 8.8.8.8). The resolver asks the **root** server → **TLD** server → **authoritative** server and returns the answer; the result is **cached** for a time (TTL).
- **Recursive query:** the resolver does all the work for the client. **Iterative query:** a server answers with the next server to ask.

**Record types:** **A** (name → IPv4), **AAAA** (name → IPv6), **CNAME** (alias), **MX** (mail server), **NS** (name server), **PTR** (IP → name), **SOA**, **TXT**.
- **Forward lookup** (URL → IP): A / AAAA records.
- **Reverse lookup** (IP → URL): **PTR** record, asked as `d.c.b.a.in-addr.arpa` (the octets reversed): 8.8.8.8 → `8.8.8.8.in-addr.arpa`.
DNS uses **UDP port 53** (TCP 53 for large answers and zone transfers).

**Java API** (`java.net.InetAddress`): `getAllByName(host)` returns **all** IP addresses of a name; `getByName(ip)` and `getCanonicalHostName()` give the name of an IP (reverse lookup).

## Pseudocode
```
main:
    loop: print "1) URL -> IP   2) IP -> URL   0) Exit";  read choice
    if choice == 1:
        read host                        // strip "https://", ":port" and "/path" if present
        addrs = InetAddress.getAllByName(host)
        for a in addrs: print a.getHostAddress() and "(IPv4)" or "(IPv6)"
    if choice == 2:
        read ip
        a = InetAddress.getByName(ip)
        name = a.getCanonicalHostName()
        if name equals ip: print "No reverse DNS"  else print ip + " -> " + name
    catch UnknownHostException: print "Host not found"
```
Run: `java DNSLookup`.

## Sample Output (real run)
```
1) URL -> IP   2) IP -> URL   0) Exit : 1
Enter URL / hostname: google.com
Host google.com resolves to:
   142.250.134.113  (IPv4)   ... (six addresses)
Enter IP address: 8.8.8.8
IP 8.8.8.8 -> dns.google
Enter URL / hostname: dns.google
   8.8.8.8  (IPv4)
   8.8.4.4  (IPv4)
```
(The exact addresses change with the place and the time.)

## Wireshark (optional)
Filter `dns`: a query and a response over UDP port 53.

## Conclusion
The program resolved URLs to IP addresses and IP addresses to URLs using DNS; the forward and reverse lookups agree.

## Viva — Questions and Answers
1. **What is DNS?** A hierarchical, distributed database that maps names to IP addresses.
2. **Which port and protocol?** UDP port 53 (TCP 53 for large responses).
3. **What is forward vs reverse lookup?** Name → IP (A/AAAA record); IP → name (PTR record).
4. **What is `in-addr.arpa`?** The special domain used for reverse lookup; the IP octets are written backwards.
5. **Name some record types.** A, AAAA, CNAME, MX, NS, PTR, SOA, TXT.
6. **Recursive vs iterative query?** Recursive: the server resolves fully for the client. Iterative: the server returns a referral to the next server.
7. **What is a resolver?** The DNS server (or library) that does the lookup on behalf of the client.
8. **What is DNS caching?** Storing answers for their TTL so that repeated lookups are faster.
9. **Why can one name give several IPs?** Load balancing and redundancy (as for google.com).
10. **Which Java methods did you use?** `InetAddress.getAllByName()` and `getCanonicalHostName()`.
11. **Why do some IPs have no reverse name?** The owner never created a PTR record.
12. **Difference between `nslookup` and your program?** The same job; `nslookup` is the command-line tool.
13. **What is the root domain?** The dot at the top of the DNS hierarchy; 13 root server addresses (many copies).

---
---

# EXPERIMENT 17 — PACKET-FORMAT ANALYZER FOR WIRESHARK CAPTURES (ETHERNET, IP, TCP, UDP) (JAVA)

`Language: Java`  `Sheet plan: 3 pages`

## Aim
Write a program to analyse the Ethernet, IP, TCP and UDP packet formats from a capture file saved by Wireshark (wired network).

## Theory
A Wireshark capture is a file of raw packets. The **pcap** file has this layout:
```
 ┌───────────────────────┐  Global header (24 bytes): magic number 0xA1B2C3D4, version, snap length, link type (1 = Ethernet)
 ├───────────────────────┤
 │ Packet header (16 B)   │  timestamp seconds, timestamp micro-seconds, captured length, original length
 │ Packet data            │  the raw frame bytes
 ├───────────────────────┤
 │ Packet header (16 B)   │
 │ Packet data            │  ... repeated for every packet
 └───────────────────────┘
```
Wireshark's newer **pcapng** format is built from **blocks** (Section Header, Interface Description, Enhanced Packet Block); my program reads both.

**Parsing idea:** the headers have **fixed byte positions** and are in **network byte order (big-endian)**. Start at byte 0 and move forward layer by layer, using the length/type fields to find the next header:
```
 byte 0   Ethernet (14 B): dst MAC [0-5], src MAC [6-11], EtherType [12-13]
            │ EtherType == 0x0800 → IPv4 starts at byte 14
 byte 14  IPv4: version/IHL [0], total length [2-3], flags/frag [6-7], TTL [8], protocol [9], checksum [10-11], src IP [12-15], dst IP [16-19]
            │ header length = IHL × 4   protocol == 6 → TCP,  17 → UDP,  1 → ICMP
 byte 14+IHL×4  TCP: src port [0-1], dst port [2-3], seq [4-7], ack [8-11], data offset [12]>>4 (×4 = header length), flags [13], window [14-15]
                UDP: src port [0-1], dst port [2-3], length [4-5], checksum [6-7]
```

## Pseudocode
```
readCapture(file):
    bytes = read whole file
    if first 4 bytes are 0xA1B2C3D4 (or swapped): pcap
        pos = 24
        while pos < size: capLen = 4-byte value at pos+8;  packet = bytes[pos+16 .. pos+16+capLen];  add;  pos += 16 + capLen
    else if first 4 bytes are 0x0A0D0D0A: pcapng
        walk the blocks (type, length);  take the data of every Enhanced Packet Block
    return list of packets

analyze(pkt, number):
    print "Packet", number, length
    eth: dst = mac(pkt[0..5]);  src = mac(pkt[6..11]);  etype = be16(pkt, 12)
    print Ethernet fields
    if etype == 0x0800:
        ihl = (pkt[14] AND 0x0F) * 4;  proto = pkt[23]
        print version, header length, total length, id, flags, TTL, protocol, checksum, src IP, dst IP
        p = 14 + ihl
        if proto == 6:   print TCP ports, seq, ack, header length = (pkt[p+12] >> 4) * 4, flags, window, checksum
        if proto == 17:  print UDP ports, length, checksum
        if proto == 1:   print ICMP type, code
    else if etype == 0x0806: print ARP fields

main(file): for each packet in readCapture(file): analyze(packet)
```
Run: save a capture in Wireshark (File → Save As), then `java PacketAnalyzer capture.pcapng` (or `capture.pcap`). `-n 5` shows the first 5 packets. Capture on the **real** adapter (loopback has a 4-byte header, not Ethernet).

## Sample Output (one TCP SYN packet)
```
Packet 3   (54 bytes on the wire)
  [Ethernet II - 14 bytes]   Destination MAC aa:bb:cc:00:00:02   Source MAC aa:bb:cc:00:00:01   EtherType 0x0800 (IPv4)
  [IPv4 - 20 bytes]          Version 4  Header length 20 (IHL=5)  Total length 40  TTL 64  Protocol 6 (TCP)
                             Source IP 192.168.1.10   Destination IP 192.168.1.20
  [TCP - 20 bytes]           Source port 50000  Destination port 5000  Sequence number 1000  Flags 0x02 [SYN]  Window 64240
```

## Conclusion
The program parsed a Wireshark capture and printed the Ethernet, IP, TCP and UDP header fields of every packet, matching what Wireshark shows.

## Viva — Questions and Answers
1. **What is a pcap file?** A file format that stores captured packets: a global header and then packets, each with a 16-byte header.
2. **How is pcapng different?** It is block-based (section, interface, packet blocks) and can hold several interfaces and comments.
3. **What is the magic number of pcap?** 0xA1B2C3D4 (it also shows the byte order).
4. **How do you find where the IP header starts?** Right after the 14-byte Ethernet header.
5. **How do you find where TCP/UDP starts?** After the IP header: IHL × 4 bytes.
6. **Why is IHL multiplied by 4?** IHL counts 32-bit words (4 bytes each).
7. **How do you know the next protocol?** The EtherType (0x0800 = IPv4) and the IP protocol field (6 TCP, 17 UDP).
8. **What is network byte order?** Big-endian (most significant byte first).
9. **How is the TCP header length found?** The top 4 bits of byte 12 (data offset) × 4.
10. **Why capture on the real adapter?** The loopback adapter has no Ethernet header, so the MAC fields would be wrong.
11. **How did you read integers from bytes?** Combine bytes with shifts: (b0 << 8) | b1 for 16 bits.
12. **What is the snap length?** The maximum number of bytes saved for each packet.

---
---

# EXPERIMENT 18 — TCP MULTITHREADED CHAT (JAVA)

`Language: Java (TCP)`  `Sheet plan: 3 pages`

## Aim
Write a program using TCP socket primitives for a multithreaded chat and show the captured packets in Wireshark.

## Theory
A normal server handles **one** client at a time: while it talks to one client the others must wait. **Multithreading** lets the server handle **many clients at the same time**: the main thread only calls `accept()`, and for every new client it starts a **new thread** that reads that client's messages.

**Thread** = a lightweight unit of execution inside a process; threads share memory (so shared data such as the client list must be thread-safe, here `ConcurrentHashMap`).

```
                    ┌─────────────────────────── SERVER ───────────────────────────┐
  Client A ◄──TCP──►│ thread A ─┐                                                   │
  Client B ◄──TCP──►│ thread B ─┼─►  broadcast(message) → writes to every other client │
  Client C ◄──TCP──►│ thread C ─┘     clients = ConcurrentHashMap<name, output stream> │
                    │ main thread: accept() in a loop, starts a thread per client    │
                    └───────────────────────────────────────────────────────────────┘
  Client has TWO threads:  main = keyboard → socket,  second thread = socket → screen   (so messages appear while you type)
```
Each client has its own TCP connection (own handshake). **Wireshark** shows one TCP conversation per client.

## Pseudocode
```
SERVER(port):
    clients = new ConcurrentHashMap<name, out>()
    ss = new ServerSocket(port)
    loop:
        s = ss.accept()
        start new Thread( handle(s) )               // main thread goes back to accept()

handle(s):
    out = writer(s);  in = reader(s)
    out.println("Enter your name");  name = in.readLine()
    clients.put(name, out);  broadcast(name + " joined")
    while (line = in.readLine()) != null and line != "/quit":
        broadcast(name + ": " + line)
    clients.remove(name);  broadcast(name + " left");  s.close()

broadcast(msg):  for every (n, o) in clients: if n != sender: o.println(msg)

CLIENT(ip, port):
    s = new Socket(ip, port)
    start new Thread( while (line = in.readLine()) != null: print line )     // receiver thread
    while (text = keyboard.readLine()) != null: out.println(text)           // main thread = sender
```
Run: `java ChatServer 5300`; in two more terminals `java ChatClient 127.0.0.1 5300` (enter a name each, `/quit` to leave).

## Wireshark
Filter `tcp.port == 5300`. One TCP stream per client (Follow → TCP Stream); Statistics → Conversations lists all connections.

## Conclusion
The multithreaded TCP server handled several chat clients at the same time, and each client's conversation was a separate TCP connection in the capture.

## Viva — Questions and Answers
1. **Why multithreading?** To serve many clients at once; otherwise one slow client blocks all others.
2. **What does the main thread of the server do?** Only `accept()`, then it starts a handler thread.
3. **Why does the client need two threads?** One reads the keyboard and sends, the other receives and prints, so both happen at once.
4. **What is a thread?** A lightweight path of execution sharing the process memory.
5. **Why `ConcurrentHashMap`?** Several threads change the client list at once; it is thread-safe.
6. **How many TCP connections for 3 clients?** Three (one per client), plus the listening socket.
7. **How does broadcast work?** The server writes the message to the output stream of every other client.
8. **Process vs thread?** A process has its own memory; threads of one process share it and are cheaper.
9. **How does a client leave?** It sends `/quit`; the server removes it from the map and closes the socket.
10. **Alternative to a thread per client?** A thread pool or non-blocking I/O (NIO / select).
11. **Why is the chat server a "peer to peer" demo?** The users talk to each other through the server relay; it shows many connections at the same time.

---
---

# EXPERIMENT 19 — UDP MULTITHREADED CHAT (JAVA)

`Language: Java (UDP)`  `Sheet plan: 3 pages`

## Aim
Write a program using UDP socket primitives for a multithreaded chat and show the captured packets in Wireshark.

## Theory
UDP has **no connections**, so the server cannot keep one socket per client. Instead it **remembers each client's (IP address, port)** in a map and uses a **single `DatagramSocket`** for everybody. Every datagram tells the server who sent it.

**My datagram protocol:**
```
 JOIN|name       client registers (server stores name → IP:port)
 MSG|text        chat message (server broadcasts it to all other known clients)
 QUIT            client leaves (server removes it)
 (server → client: plain text lines)
```
**Design:** the server's main thread calls `receive()` in a loop; each datagram is handed to a **thread pool** (4 workers) that updates the map and sends the broadcast copies. The client has two threads: main = keyboard → `send`, second = `receive` → screen.

```
 Client A ──JOIN|Alice──►┐                      ┌── text ──► Client B
 Client B ──MSG|hello───►┤  SERVER (1 socket,   ├── text ──► Client A
                         │  map name→IP:port,   │
                         └─ thread pool)  ──────┘
```
**TCP chat vs UDP chat**

| | TCP chat | UDP chat |
|---|---|---|
| Connection | One per client, handshake | None |
| Delivery | Guaranteed, ordered | May be lost / reordered |
| Server tracks clients by | the connected socket | the (IP, port) map |
| Wireshark | SYN … FIN visible | only datagrams |

## Pseudocode
```
SERVER(port):
    socket = new DatagramSocket(port);  clients = new ConcurrentHashMap<name, address+port>()
    pool = fixed thread pool of 4
    loop:
        receive datagram p
        pool.submit( handle(p) )

handle(p):
    text = string of p;  sender = p.address + p.port
    if text starts with "JOIN|":  name = rest;  clients.put(name, sender);  broadcast(name + " joined")
    if text starts with "MSG|":   broadcast(nameOf(sender) + ": " + rest)
    if text == "QUIT":            clients.remove(nameOf(sender));  broadcast(name + " left")

broadcast(msg): for every client (except the sender): socket.send(new DatagramPacket(msg bytes, address, port))

CLIENT(name, ip, port):
    socket = new DatagramSocket();  send "JOIN|" + name to ip:port
    start new Thread( loop: receive datagram; print its text )
    while (text = keyboard.readLine()) != null:
        if text == "/quit": send "QUIT"; break
        send "MSG|" + text to ip:port
```
Run: `java UDPChatServer 5400`; `java UDPChatClient Alice 127.0.0.1 5400` and `java UDPChatClient Bob 127.0.0.1 5400` in other terminals.

## Wireshark
Filter `udp.port == 5400`: separate datagrams for JOIN, each MSG and each broadcast copy; no SYN or FIN.

## Conclusion
A multithreaded UDP chat server served several clients using a single socket and a client address table; unlike TCP there is no connection set-up and no guarantee of delivery.

## Viva — Questions and Answers
1. **How does the UDP server know its clients?** It stores each client's IP and port when the client sends JOIN.
2. **Why only one socket on the server?** UDP is connectionless: the same socket receives datagrams from everybody.
3. **Why a thread pool?** A fixed set of worker threads handles incoming datagrams without creating a thread each time.
4. **What are the drawbacks of UDP chat?** Messages can be lost, duplicated or arrive out of order.
5. **What is your datagram protocol?** `JOIN|name`, `MSG|text`, `QUIT`.
6. **UDP chat vs TCP chat?** TCP: connection per client, reliable. UDP: no connection, lighter, unreliable.
7. **How does broadcast work here?** The server sends one datagram to each stored client address.
8. **What does the client's second thread do?** Receives datagrams and prints them while the user is typing.
9. **What does Wireshark show?** Only UDP datagrams; no handshake.
10. **Where is UDP preferred?** Real-time services such as voice, video and games, where speed matters more than perfect delivery.
11. **How can reliability be added?** Sequence numbers and ACKs with retransmission in the application (as in Experiments 5–7).

---

*End of guide. Read the Viva sections the night before; write only the Aim, Theory, Pseudocode/Commands, Sample Output and Conclusion on the sheet.*
