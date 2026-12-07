import java.net.*;

// One-bit sliding window (Stop-and-Wait ARQ) - SENDER (peer 1).
// Usage: java OneBitSender [receiverIP=127.0.0.1] [port=6000] [totalFrames=6]
public class OneBitSender {
    public static void main(String[] args) throws Exception {
        String ip   = args.length > 0 ? args[0] : "127.0.0.1";
        int port    = args.length > 1 ? Integer.parseInt(args[1]) : 6000;
        int total   = args.length > 2 ? Integer.parseInt(args[2]) : 6;

        DatagramSocket socket = new DatagramSocket();
        socket.setSoTimeout(1000);                           // retransmission timer = 1 second
        InetAddress addr = InetAddress.getByName(ip);
        int bit = 0;                                         // window size 1 -> sequence number is a single bit

        for (int i = 0; i < total; i++) {
            byte[] frame = ("DATA|" + bit + "|Message " + i).getBytes();
            boolean acked = false;
            while (!acked) {
                socket.send(new DatagramPacket(frame, frame.length, addr, port));
                System.out.println("SEND  frame " + i + " (seq bit " + bit + ")");
                try {
                    byte[] buf = new byte[64];
                    DatagramPacket r = new DatagramPacket(buf, buf.length);
                    socket.receive(r);                       // wait for the ACK (max 1 s)
                    String ack = new String(r.getData(), 0, r.getLength());
                    if (ack.equals("ACK|" + bit)) {
                        System.out.println("ACK   received: " + ack + "  -> next frame");
                        acked = true;
                    } else {
                        System.out.println("IGNORE stale " + ack);
                    }
                } catch (SocketTimeoutException e) {
                    System.out.println("TIMEOUT -> retransmit frame " + i);
                }
            }
            bit ^= 1;                                        // flip 0 <-> 1 for the next frame
        }
        System.out.println("All " + total + " frames delivered and acknowledged.");
        socket.close();
    }
}
