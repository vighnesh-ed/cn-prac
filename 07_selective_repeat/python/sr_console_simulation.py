"""Selective Repeat console simulation (no network). Same prompts/output as SelectiveRepeat_console_simulation.java"""
n = int(input("Enter number of frames: "))
window = int(input("Enter window size: "))
lost = int(input("Enter frame number to simulate loss: "))
base = 0
print("\n--- Selective Repeat Simulation ---")
while base < n:
    end = min(base + window, n)
    print("\nSending window:")
    for i in range(base, end):
        print(f"Sending Frame {i}")
        if i == lost: print(f"Frame {i} LOST!")
        else:
            print(f"Frame {i} received and buffered"); print(f"ACK {i} received")
    if base <= lost < end:
        print(f"\nTimeout for Frame {lost}")
        print(f"Selective Repeat: Retransmitting ONLY Frame {lost}")
        print(f"Retransmitting Frame {lost}")
        print(f"ACK {lost} received")
        lost = -1
    base = end
print("\nAll frames transmitted successfully.")
