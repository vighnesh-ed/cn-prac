// CRC helper: modulo-2 (XOR) long division on bit strings.
public class CRC {
    // remainder of (bits) divided by (divisor); bits must already include appended zeros when generating
    static String remainder(String bits, String divisor) {
        char[] t = bits.toCharArray();
        int dl = divisor.length();
        for (int i = 0; i + dl <= t.length; i++)
            if (t[i] == '1')
                for (int j = 0; j < dl; j++) t[i + j] = (t[i + j] == divisor.charAt(j)) ? '0' : '1';
        return new String(t, t.length - (dl - 1), dl - 1);
    }
    static String crcOf(String data, String divisor) {              // append r zeros, divide, return r-bit CRC
        return remainder(data + "0".repeat(divisor.length() - 1), divisor);
    }
    static boolean ok(String frame, String divisor) {               // receiver check: remainder must be all zeros
        return remainder(frame, divisor).chars().allMatch(c -> c == '0');
    }
    static String toBits(String s) {
        StringBuilder sb = new StringBuilder();
        for (char c : s.toCharArray()) sb.append(String.format("%8s", Integer.toBinaryString(c & 0xFF)).replace(' ', '0'));
        return sb.toString();
    }
    static String toText(String bits) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i + 8 <= bits.length(); i += 8) sb.append((char) Integer.parseInt(bits.substring(i, i + 8), 2));
        return sb.toString();
    }
}
