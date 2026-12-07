import java.io.*;
import java.net.*;

// Hamming-code SENDER (peer 1): encodes each ASCII character, optionally flips one bit, sends over TCP.
// Usage: java HammingSender <message> [receiverIP=127.0.0.1] [port=7000] [dataBits=8] [flipPos=0] [flipChar=0]
//   flipPos  = bit position to flip, counted from the RIGHT starting at 1 (0 = send without error)
//   flipChar = index of the character whose codeword gets the error
public class HammingSender {
    public static void main(String[] a) throws Exception {
        String msg  = a.length > 0 ? a[0] : "Hi";
        String ip   = a.length > 1 ? a[1] : "127.0.0.1";
        int port    = a.length > 2 ? Integer.parseInt(a[2]) : 7000;
        int m       = a.length > 3 ? Integer.parseInt(a[3]) : 8;
        int flipPos = a.length > 4 ? Integer.parseInt(a[4]) : 0;
        int flipCh  = a.length > 5 ? Integer.parseInt(a[5]) : 0;

        StringBuilder out = new StringBuilder();
        for (int i = 0; i < msg.length(); i++) {
            String cw = Hamming.encode(msg.charAt(i), m);
            System.out.println("'" + msg.charAt(i) + "' -> " + cw);
            if (i == flipCh && flipPos > 0) {                       // inject the error
                char[] c = cw.toCharArray();
                int idx = c.length - flipPos;                        // position from right -> string index
                c[idx] = c[idx] == '0' ? '1' : '0';
                cw = new String(c);
                System.out.println("   (error injected at position " + flipPos + ") -> " + cw);
            }
            out.append(cw).append(' ');
        }
        try (Socket s = new Socket(ip, port); PrintWriter w = new PrintWriter(s.getOutputStream(), true)) {
            w.println(out.toString().trim());
            System.out.println("Sent: " + out.toString().trim());
        }
    }
}
