import java.net.*;

// Go-Back-N SENDER (peer 1).
// Usage: java GBNSender [receiverIP=127.0.0.1] [port=6100] [totalFrames=10] [windowSize=4]
public class GBNSender {
    public static void main(String[] a) throws Exception {
        String ip = a.length > 0 ? a[0] : "127.0.0.1";
        int port  = a.length > 1 ? Integer.parseInt(a[1]) : 6100;
        int total = a.length > 2 ? Integer.parseInt(a[2]) : 10;
        int N     = a.length > 3 ? Integer.parseInt(a[3]) : 4;
        DatagramSocket s = new DatagramSocket();
        s.setSoTimeout(1000);                               // timer for the oldest unACKed frame
        InetAddress addr = InetAddress.getByName(ip);
        int base = 0, next = 0;                             // base = oldest unACKed, next = next to send
        while (base < total) {
            while (next < base + N && next < total) {       // fill the window
                byte[] f = ("DATA|" + next + "|Message " + next).getBytes();
                s.send(new DatagramPacket(f, f.length, addr, port));
                System.out.println("SEND frame " + next + "   window [" + base + ".." + (base + N - 1) + "]");
                next++;
            }
            try {
                DatagramPacket r = new DatagramPacket(new byte[64], 64);
                s.receive(r);
                int ack = Integer.parseInt(new String(r.getData(), 0, r.getLength()).split("\\|")[1]);
                if (ack > base) { base = ack; }             // cumulative ACK slides the window
                System.out.println("ACK " + ack + " received -> base = " + base);
            } catch (SocketTimeoutException e) {
                System.out.println("TIMEOUT -> go back, resend from frame " + base);
                next = base;                                // retransmit the whole window
            }
        }
        System.out.println("All " + total + " frames acknowledged.");
    }
}
