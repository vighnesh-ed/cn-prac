import java.net.*;

// Selective Repeat SENDER (peer 1). Each frame has its own timer; only the lost frame is resent.
// Usage: java SRSender [receiverIP=127.0.0.1] [port=6200] [totalFrames=10] [windowSize=4]
public class SRSender {
    public static void main(String[] a) throws Exception {
        String ip = a.length > 0 ? a[0] : "127.0.0.1";
        int port  = a.length > 1 ? Integer.parseInt(a[1]) : 6200;
        int total = a.length > 2 ? Integer.parseInt(a[2]) : 10;
        int N     = a.length > 3 ? Integer.parseInt(a[3]) : 4;
        DatagramSocket s = new DatagramSocket();
        s.setSoTimeout(100);                                // poll every 100 ms
        InetAddress addr = InetAddress.getByName(ip);
        boolean[] acked = new boolean[total];
        boolean[] sent  = new boolean[total];
        long[] sentAt = new long[total];
        int base = 0, next = 0;
        while (base < total) {
            while (next < base + N && next < total) { send(s, addr, port, next, "sent"); sent[next] = true; sentAt[next] = System.currentTimeMillis(); next++; }
            try {
                DatagramPacket r = new DatagramPacket(new byte[64], 64);
                s.receive(r);
                int k = Integer.parseInt(new String(r.getData(), 0, r.getLength()).split("\\|")[1]);
                if (!acked[k]) { acked[k] = true; System.out.println("ACK " + k + " received"); }
                while (base < total && acked[base]) base++;  // slide window past ACKed frames
                if (k >= 0) System.out.println("   window base = " + base);
            } catch (SocketTimeoutException e) { /* check timers below */ }
            for (int i = base; i < next; i++)
                if (!acked[i] && System.currentTimeMillis() - sentAt[i] > 1000) {
                    System.out.println("TIMEOUT frame " + i + " -> resend ONLY frame " + i);
                    send(s, addr, port, i, "resent");
                    sentAt[i] = System.currentTimeMillis();
                }
        }
        System.out.println("All " + total + " frames acknowledged.");
    }
    static void send(DatagramSocket s, InetAddress addr, int port, int seq, String what) throws Exception {
        byte[] f = ("DATA|" + seq + "|Message " + seq).getBytes();
        s.send(new DatagramPacket(f, f.length, addr, port));
        System.out.println("SEND frame " + seq + " (" + what + ")");
    }
}
