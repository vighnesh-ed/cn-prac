Topology to build: 1 router, 1 switch, 4 PCs. PC1,PC2 -> Fa0/1-2 (VLAN 10, 192.168.10.x, gw 192.168.10.1); PC3,PC4 -> Fa0/3-4 (VLAN 20, 192.168.20.x, gw 192.168.20.1).
Switch uplink to router: switchport mode trunk. Then ping between VLANs to prove router-on-a-stick works.
NOTE: these standard IOS commands were not executed in Packet Tracer in my environment - run them once before the exam.
