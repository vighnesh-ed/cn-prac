import java.net.*;
import java.util.*;

// One-bit sliding window (Stop-and-Wait ARQ) - RECEIVER (peer 2). Run this first.
// Usage: java OneBitReceiver [port=6000] [lossPercent=25] [totalFrames=6]
public class OneBitReceiver {
    public static void main(String[] args) throws Exception {
        int port  = args.length > 0 ? Integer.parseInt(args[0]) : 6000;
        int loss  = args.length > 1 ? Integer.parseInt(args[1]) : 25;
        int total = args.length > 2 ? Integer.parseInt(args[2]) : 6;

        DatagramSocket socket = new DatagramSocket(port);   // bind: wait for datagrams on this port
        socket.setSoTimeout(4000);
        Random rnd = new Random(7);                          // fixed seed -> same "losses" every run
        int expected = 0;                                    // the 1-bit sequence number we expect next
        int delivered = 0;
        System.out.println("Receiver listening on UDP " + port + " (simulated loss " + loss + "%)");

        while (true) {
            byte[] buf = new byte[1024];
            DatagramPacket p = new DatagramPacket(buf, buf.length);
            try {
                socket.receive(p);
            } catch (SocketTimeoutException e) {
                if (delivered >= total) break;               // everything delivered and sender is silent: done
                continue;
            }
            String[] f = new String(p.getData(), 0, p.getLength()).split("\\|", 3);   // DATA|bit|text
            int bit = Integer.parseInt(f[1]);

            if (rnd.nextInt(100) < loss) {                   // frame "lost/corrupted" on the way
                System.out.println("DATA bit=" + bit + " LOST (simulated) - no ACK sent");
                continue;
            }
            if (bit == expected) {
                System.out.println("DATA bit=" + bit + " accepted -> delivered: \"" + f[2] + "\"");
                expected ^= 1;                               // flip the expected bit 0 <-> 1
                delivered++;
            } else {
                System.out.println("DATA bit=" + bit + " is a DUPLICATE -> discarded, ACK again");
            }
            if (rnd.nextInt(100) < loss) {                   // the ACK itself gets lost
                System.out.println("ACK  " + bit + " LOST (simulated)");
                continue;
            }
            byte[] ack = ("ACK|" + bit).getBytes();
            socket.send(new DatagramPacket(ack, ack.length, p.getAddress(), p.getPort()));
            System.out.println("ACK  " + bit + " sent");
        }
        System.out.println("Receiver done. Frames delivered in order: " + delivered);
        socket.close();
    }
}
