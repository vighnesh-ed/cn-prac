import java.net.*;
import java.util.*;

// Selective Repeat RECEIVER (peer 2). Buffers out-of-order frames, ACKs each frame individually.
// Usage: java SRReceiver [port=6200] [lossPercent=20] [totalFrames=10] [windowSize=4]
public class SRReceiver {
    public static void main(String[] a) throws Exception {
        int port  = a.length > 0 ? Integer.parseInt(a[0]) : 6200;
        int loss  = a.length > 1 ? Integer.parseInt(a[1]) : 20;
        int total = a.length > 2 ? Integer.parseInt(a[2]) : 10;
        int N     = a.length > 3 ? Integer.parseInt(a[3]) : 4;
        DatagramSocket s = new DatagramSocket(port);
        s.setSoTimeout(5000);
        Random rnd = new Random(5);
        String[] buf = new String[total];                   // receive buffer
        int rcvBase = 0;                                    // next frame to deliver to the application
        System.out.println("SR receiver on UDP " + port + ", simulated loss " + loss + "%");
        while (true) {
            DatagramPacket p = new DatagramPacket(new byte[256], 256);
            try { s.receive(p); } catch (SocketTimeoutException e) { if (rcvBase >= total) break; else continue; }
            String[] f = new String(p.getData(), 0, p.getLength()).split("\\|", 3);
            int seq = Integer.parseInt(f[1]);
            if (rnd.nextInt(100) < loss) { System.out.println("Frame " + seq + " LOST (simulated)"); continue; }
            if (seq >= rcvBase - N && seq < rcvBase + N) {  // inside window (or an old one whose ACK was lost)
                if (seq >= rcvBase && buf[seq] == null) {
                    buf[seq] = f[2];
                    System.out.println("Frame " + seq + " received" + (seq == rcvBase ? "" : " (buffered, out of order)"));
                } else {
                    System.out.println("Frame " + seq + " duplicate -> re-ACK");
                }
                byte[] ack = ("ACK|" + seq).getBytes();     // individual ACK
                s.send(new DatagramPacket(ack, ack.length, p.getAddress(), p.getPort()));
                System.out.println("   ACK " + seq + " sent");
                while (rcvBase < total && buf[rcvBase] != null) {   // deliver everything now in order
                    System.out.println("   >> delivered to application: \"" + buf[rcvBase] + "\"");
                    rcvBase++;
                }
            }
        }
        System.out.println("Receiver done. Delivered " + rcvBase + " frames in order.");
    }
}
