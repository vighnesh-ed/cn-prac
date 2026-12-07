EXPERIMENT 9 - Dynamic routing with RIP (RIPv2) in Cisco Packet Tracer
NOTE: these standard IOS commands were not executed in Packet Tracer in my environment - run them once before the exam.

TOPOLOGY (same as experiment 8, so you can reuse the Packet Tracer file - just replace OSPF by RIP)
  PC0,PC1 -- Switch -- Router0 (Se2/0) ==10.0.0.0/30== (Se2/0) Router1 (Se3/0) ==10.0.0.4/30== (Se3/0) Router2 -- Switch -- PC4,PC5
                                                              |
                                                          Router1 Fa0/0 -- Switch -- PC2,PC3
  Routers: 2621XM or 1841 with serial module (WIC-2T) - same ones you used for OSPF. Serial cable: Router1 is the DCE end (clock rate 64000).

STEPS
 1. Build the topology, set PC IPs from pc_ip_addresses.txt.
 2. Click each router > CLI > press Enter > paste router0_config.txt / router1_config.txt / router2_config.txt.
    (If you reuse the OSPF project first remove OSPF:  configure terminal > no router ospf 1)
 3. Wait ~30-60 s (or press Fast Forward Time). RIP sends updates every 30 s.

VERIFY (screenshots)
   Router0#show ip route          -> lines starting with R, e.g.  R 192.168.3.0/24 [120/2] via 10.0.0.2   (120 = RIP admin distance, 2 = hop count)
   Router0#show ip protocols      -> "Routing Protocol is rip", version 2, networks, update timer 30 s
   Router1#show ip rip database   -> every network learned and its hop count
   Router1#debug ip rip           -> shows the 30-second updates being sent/received   (undebug all to stop)
   PC0 > Command Prompt:  ping 192.168.2.2   ping 192.168.3.2   tracert 192.168.3.2     (first ping may time out because of ARP)

THEORY IN FIVE LINES (viva)
   RIP = distance-vector protocol; metric = hop count; maximum 15 hops (16 = unreachable); updates every 30 s; AD 120.
   RIPv1 is classful and has no subnet mask in updates; RIPv2 is classless (VLSM) and uses multicast 224.0.0.9.
   "network" statements are CLASSFUL (network 10.0.0.0 covers both 10.0.0.0/30 and 10.0.0.4/30).
   "no auto-summary" stops RIP summarising to class boundaries (needed with subnets such as 10.0.0.x/30).
   OSPF (experiment 8) is link-state: uses cost, areas and wildcard masks; converges faster than RIP.
