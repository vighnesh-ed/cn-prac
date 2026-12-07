import java.io.*;
import java.net.*;

// CRC RECEIVER (peer 2): DETECTS errors (remainder != 0) and tries to CORRECT a single-bit error
// by flipping each bit in turn until the remainder becomes zero.
// Usage: java CRCReceiver [port=7100]     (run first)
public class CRCReceiver {
    public static void main(String[] a) throws Exception {
        int port = a.length > 0 ? Integer.parseInt(a[0]) : 7100;
        try (ServerSocket ss = new ServerSocket(port)) {
            System.out.println("CRC receiver waiting on TCP " + port + " ...");
            try (Socket s = ss.accept(); BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()))) {
                String[] p = in.readLine().trim().split(" ");
                String div = p[0], frame = p[1];
                int r = div.length() - 1;
                System.out.println("Received frame : " + frame);
                System.out.println("Remainder      : " + CRC.remainder(frame, div));
                if (CRC.ok(frame, div)) {
                    System.out.println("RESULT: no error detected.");
                } else {
                    System.out.println("RESULT: ERROR DETECTED (remainder is not zero).");
                    boolean fixed = false;
                    for (int i = 0; i < frame.length() && !fixed; i++) {            // single-bit correction by trial
                        char[] c = frame.toCharArray();
                        c[i] = c[i] == '0' ? '1' : '0';
                        String t = new String(c);
                        if (CRC.ok(t, div)) {
                            System.out.println("CORRECTED: flipping bit " + i + " gives remainder 0.");
                            frame = t; fixed = true;
                        }
                    }
                    if (!fixed) System.out.println("Could not correct (more than one bit wrong) -> ask for retransmission.");
                }
                String data = frame.substring(0, frame.length() - r);
                System.out.println("Message        : " + CRC.toText(data));
            }
        }
    }
}
