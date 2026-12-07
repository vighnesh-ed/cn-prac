"""Go-Back-N console simulation (no network). Same prompts/output as GoBackN_console_simulation.java"""
n = int(input("Enter number of frames: "))
window = int(input("Enter window size: "))
lost = int(input("Enter frame number to simulate loss: "))
base = 0
print("\n--- Go-Back-N Simulation ---")
while base < n:
    end = min(base + window, n)
    print("\nSending window:")
    for i in range(base, end):
        print(f"Sending Frame {i}")
        if i == lost: print(f"Frame {i} LOST!")
        elif i > lost and lost >= base: print(f"Frame {i} received but discarded (waiting for Frame {lost})")
        else: print(f"ACK {i} received")
    if base <= lost < end:
        print(f"\nTimeout for Frame {lost}")
        print(f"Go-Back-N: Retransmitting from Frame {lost}")
        for i in range(lost, end):
            print(f"Retransmitting Frame {i}")
            print(f"ACK {i} received")
        base = end; lost = -1
    else:
        base = end
print("\nAll frames transmitted successfully.")
