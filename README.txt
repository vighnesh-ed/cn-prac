CN PRACTICAL EXAM - SOLVED PROGRAMS, NEW LIST (1-19) - IN C++, JAVA AND PYTHON
Vighnesh Kumar Gupta | Roll 43 | TY CS Div L Batch 2 | PRN 12412160
Same experiments and numbering as CN_Solved_New_List (your earlier folder is untouched) - this one adds the missing languages.

WHAT THIS FOLDER IS
  Every program that can exist in more than one language is here in THREE: C++ (cpp/), Java (java/) and Python (python/).
  Pick whichever language the examiner allows - they all do the same thing with the same prompts, the same output and the same wire format,
  so a Java client works against a Python server, a C++ receiver works with a Java sender, and so on (tested for every pairing).
  Not duplicated: Packet Tracer / Cisco IOS configs and command lists (they are text, not code).

WHICH LANGUAGE SHOULD I USE?
  Say what the examiner says. If no language is given: C++ for the basic programs (line coding, Hamming, CRC, subnetting, simulations),
  Java for the socket programs (TCP / UDP / chat / file transfer) because that is what your professor's sample code uses.
  Python is the backup if Python is allowed (shortest to type, and you can still use it from a USB stick with no compiler).

HOW TO BUILD AND RUN
  Linux / macOS / WSL :  bash build_all.sh                 (compiles all C++ and Java in one go)
  Windows              :  build_all.bat                     (needs MinGW-w64 g++ and the JDK on PATH)
  Then open an experiment folder and follow its RUN.txt - every command is written for all three languages.
  Rules used everywhere:  run commands FROM the experiment folder; receiver/server first, sender/client second; 127.0.0.1 on one PC, the other PC's IP on two PCs.
  Windows names: C++ programs are cpp\<name>.exe, Python is  python python\<file>.py  (or  py ...).

LANGUAGE MATRIX  (source files per language, helper files included)

  No   Experiment                                                C++     Java    Python  
  ---------------------------------------------------------------------------------------
  1    Line coding (all schemes + SVG waveforms)                 1       1       1       
  2a   Small LAN + networking commands                           (text: Packet Tracer / commands - no code)
  2b   Switch / router configuration (Packet Tracer)             (text: Packet Tracer / commands - no code)
  3    Hamming code for ASCII, P2P + stand-alone                 4       5       5       
  4    CRC detect + correct, P2P + stand-alone + CRC-32          4       5       5       
  5    One-bit sliding window (stop-and-wait), UDP               2       2       3       
  6    Go-Back-N, UDP + console simulation                       3       3       4       
  7    Selective Repeat, UDP + console simulation                3       3       4       
  8    OSPFv2 (Packet Tracer)                                    (text: Packet Tracer / commands - no code)
  9    RIP (Packet Tracer)                                       (text: Packet Tracer / commands - no code)
  10   TCP hello + file transfer + calculators (menu)            2       2       3       
  11   TCP calculators (arithmetic, trigonometry)                2       2       3       
  12   TCP audio + video transfer                                2       2       3       
  13   UDP file transfer (script/text/audio/video)               1       1       1       
  14   TCP/UDP demo programs for Wireshark                       4       4       4       
  15   Subnet calculator (info / FLSM / VLSM)                    1       1       1       
  16   DNS lookup (IP <-> URL)                                   1       1       1       
  17   Packet-format analyzer (pcap + pcapng)                    1       1       2       
  18   TCP multithreaded chat                                    2       2       2       
  19   UDP multithreaded chat                                    2       2       2       

TESTED HERE (my environment)
  Linux: every C++, Java and Python program compiled and run. For each network program I ran EVERY sender/receiver (or client/server) pairing across the three
  languages - e.g. Java receiver with C++ sender, Python receiver with Java sender - and all gave the same result; files transferred byte-identical (cmp).
  Simulated-loss programs (ARQ) use the same random sequence in all three languages (Java's generator is reproduced exactly), so the same frames are "lost".
  Windows: all C++ files were compile-checked with the MinGW-w64 cross-compiler (Winsock + std::thread) but I could not RUN Windows binaries here.
  If one fails to build on your laptop, build_all.bat prints FAILED with the compiler message - or just use the Java or Python version of that experiment.
  NOT RUN HERE (no Packet Tracer / Wireshark / internet): Packet Tracer configs, Wireshark captures, DNS lookups of real internet hosts.

SMALL FIXES MADE IN THIS FOLDER (your original folders are untouched)
  * 11_tcp_calculators: very large results (e.g. POW 10 20) printed a wrong number because Math.round overflowed - the 6-decimal rounding now only applies below 1e12 (all 3 languages).
  * 03_hamming_ascii/hamming_decoder_given.cpp: "no error" (syndrome 0) wrote one element past the array - now guarded; output is unchanged.
  * 16_dns_lookup: an address like  https://host:8080/page  was mistaken for an IPv6 address - fixed. The Python version now prints exactly like the Java one.
  * 10_tcp_hello_file: the Java client has the server IP as a constant in the source; the C++ and Python clients take it as a command-line argument instead.
  * 14_packet_formats_wireshark: the demo programs print text ("got Hello from CN Lab") instead of Python's b'...' byte notation, the same in all three languages.
