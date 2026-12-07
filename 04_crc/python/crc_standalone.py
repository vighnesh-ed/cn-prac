"""CRC generator + checker - same prompts and output as crc.cpp."""
def bit_division(data, divisor):
    d = list(data); n = len(divisor)
    for i in range(len(d) - n + 1):
        if d[i] == "1":
            for j in range(n):
                d[i + j] = "0" if d[i + j] == divisor[j] else "1"
    return "".join(d)

print("Enter the data bits"); code = input().strip()
print("Enter the divisor"); divisor = input().strip()
r = len(divisor) - 1
result = bit_division(code + "0" * r, divisor)
crc_bit = result[len(result) - r:]
print("CRC Bit:", crc_bit)
print("Transmitted code:", code + crc_bit)
received = input("Enter recieved bit: ").strip()
if len(received) < len(divisor):
    print("Received word is shorter than the divisor")
else:
    check = bit_division(received, divisor)
    print("Error Detected" if "1" in check[len(check) - r:] else "No error found")
