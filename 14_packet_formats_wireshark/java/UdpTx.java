import java.net.*;

// UDP sender for the Wireshark packet-format demo: one datagram to port 5005
public class UdpTx {
    public static void main(String[] a) throws Exception {
        try (DatagramSocket s = new DatagramSocket()) {
            byte[] d = "Hello from CN Lab".getBytes();
            s.send(new DatagramPacket(d, d.length, InetAddress.getByName("127.0.0.1"), 5005));
            System.out.println("sent");
        }
    }
}
