import java.net.*;
import java.util.*;

// Go-Back-N RECEIVER (peer 2). Run first.
// Usage: java GBNReceiver [port=6100] [lossPercent=20] [totalFrames=10]
public class GBNReceiver {
    public static void main(String[] a) throws Exception {
        int port  = a.length > 0 ? Integer.parseInt(a[0]) : 6100;
        int loss  = a.length > 1 ? Integer.parseInt(a[1]) : 20;
        int total = a.length > 2 ? Integer.parseInt(a[2]) : 10;
        DatagramSocket s = new DatagramSocket(port);
        s.setSoTimeout(5000);
        Random rnd = new Random(3);
        int expected = 0;                                   // receiver window size is 1 in GBN
        System.out.println("GBN receiver on UDP " + port + ", simulated loss " + loss + "%");
        while (true) {
            DatagramPacket p = new DatagramPacket(new byte[256], 256);
            try { s.receive(p); } catch (SocketTimeoutException e) { if (expected >= total) break; else continue; }
            int seq = Integer.parseInt(new String(p.getData(), 0, p.getLength()).split("\\|")[1]);
            if (rnd.nextInt(100) < loss) { System.out.println("Frame " + seq + " LOST (simulated)"); continue; }
            if (seq == expected) {
                System.out.println("Frame " + seq + " in order -> delivered");
                expected++;
            } else {
                System.out.println("Frame " + seq + " OUT OF ORDER (expected " + expected + ") -> discarded");
            }
            byte[] ack = ("ACK|" + expected).getBytes();    // cumulative ACK = next frame I want
            s.send(new DatagramPacket(ack, ack.length, p.getAddress(), p.getPort()));
            System.out.println("   ACK " + expected + " sent");
        }
        System.out.println("Receiver done. Delivered " + expected + " frames in order.");
    }
}
