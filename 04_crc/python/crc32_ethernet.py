"""Real CRC-32 (Ethernet / zip), bit by bit.  Check value for "123456789" must be 0xCBF43926."""
def crc32(s):
    crc = 0xFFFFFFFF
    for c in s.encode():
        crc ^= c
        for _ in range(8):
            crc = (crc >> 1) ^ 0xEDB88320 if crc & 1 else crc >> 1
    return ~crc & 0xFFFFFFFF

m = "123456789"
print(f'CRC-32("{m}") = 0x{crc32(m):08X}')
