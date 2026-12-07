EXPERIMENT 8 - Dynamic routing via single-area OSPFv2 (Cisco Packet Tracer)
NOTE: these standard IOS commands were not executed in Packet Tracer in my environment - run them once before the exam.
Topology: 3 routers in a row, serial links (Router1 = DCE, clock rate 64000), one switch + 2 PCs per router. Addresses: pc_ip_addresses.txt.
Steps: place devices > cable (Router0 Se2/0 <-> Router1 Se2/0, Router1 Se3/0 <-> Router2 Se3/0) > set PC IPs > paste router0/1/2_config.txt in each router's CLI.
Verify: see verify.txt (show ip ospf neighbor -> FULL; show ip route -> O routes [110/..]; pings between PCs of different routers).
Key lines: "router ospf 1" (process id is local only), "network <address> <WILDCARD mask> area 0" (wildcard = inverse of subnet mask: /24 -> 0.0.0.255, /30 -> 0.0.0.3).
All routers in area 0 = single-area OSPFv2. Next experiment (9) does the same job with RIP.
