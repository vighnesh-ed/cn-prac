// Real CRC-32 (Ethernet / zip), bit by bit. Check value for "123456789" must be 0xCBF43926.
public class CRC32Ethernet {
    static int crc32(String s) {
        int crc = 0xFFFFFFFF;
        for (byte b : s.getBytes()) {
            crc ^= (b & 0xFF);
            for (int k = 0; k < 8; k++) crc = (crc & 1) != 0 ? (crc >>> 1) ^ 0xEDB88320 : (crc >>> 1);
        }
        return ~crc;
    }
    public static void main(String[] args) {
        String m = "123456789";
        System.out.printf("CRC-32(\"%s\") = 0x%08X%n", m, crc32(m));
    }
}
