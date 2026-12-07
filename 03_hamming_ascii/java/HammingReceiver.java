import java.io.*;
import java.net.*;

// Hamming-code RECEIVER (peer 2): detects AND corrects a single-bit error in every character.
// Usage: java HammingReceiver [port=7000] [dataBits=8]      (run first)
public class HammingReceiver {
    public static void main(String[] a) throws Exception {
        int port = a.length > 0 ? Integer.parseInt(a[0]) : 7000;
        int m    = a.length > 1 ? Integer.parseInt(a[1]) : 8;
        try (ServerSocket ss = new ServerSocket(port)) {
            System.out.println("Hamming receiver waiting on TCP " + port + " ...");
            try (Socket s = ss.accept();
                 BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()))) {
                String line = in.readLine();                       // codewords separated by spaces
                StringBuilder text = new StringBuilder();
                for (String cw : line.trim().split(" ")) {
                    int[] r = Hamming.decode(cw, m);               // {char, errorPosition}
                    if (r[1] == 0) System.out.println(cw + " -> no error      -> '" + (char) r[0] + "'");
                    else System.out.println(cw + " -> error at position " + r[1] + " (from right) CORRECTED -> '" + (char) r[0] + "'");
                    text.append((char) r[0]);
                }
                System.out.println("Recovered message: " + text);
            }
        }
    }
}
