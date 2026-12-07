import java.io.*;
import java.net.*;

// CRC SENDER (peer 1). Converts text to bits, appends the CRC, optionally corrupts one bit, sends frame over TCP.
// Usage: java CRCSender <message> [ip=127.0.0.1] [port=7100] [divisor=10001000000100001] [flipBit=-1]
//   divisor default = CRC-16-CCITT (x^16 + x^12 + x^5 + 1).   flipBit = index (0-based, from left) to corrupt, -1 = none
public class CRCSender {
    public static void main(String[] a) throws Exception {
        String msg = a.length > 0 ? a[0] : "Hello";
        String ip  = a.length > 1 ? a[1] : "127.0.0.1";
        int port   = a.length > 2 ? Integer.parseInt(a[2]) : 7100;
        String div = a.length > 3 ? a[3] : "10001000000100001";
        int flip   = a.length > 4 ? Integer.parseInt(a[4]) : -1;

        String data = CRC.toBits(msg);
        String crc  = CRC.crcOf(data, div);
        String frame = data + crc;
        System.out.println("Data bits : " + data);
        System.out.println("Divisor   : " + div);
        System.out.println("CRC       : " + crc);
        System.out.println("Frame     : " + frame);
        if (flip >= 0) {
            char[] c = frame.toCharArray();
            c[flip] = c[flip] == '0' ? '1' : '0';
            frame = new String(c);
            System.out.println("Corrupted : " + frame + "   (bit " + flip + " flipped)");
        }
        try (Socket s = new Socket(ip, port); PrintWriter w = new PrintWriter(s.getOutputStream(), true)) {
            w.println(div + " " + frame);                            // receiver must know the generator polynomial
            System.out.println("Frame sent.");
        }
    }
}
