import java.net.*;

// UDP receiver for the Wireshark packet-format demo (port 5005). Capture: udp.port == 5005
public class UdpRx {
    public static void main(String[] a) throws Exception {
        try (DatagramSocket r = new DatagramSocket(5005, InetAddress.getByName("127.0.0.1"))) {
            System.out.println("listening on UDP 5005 ...");
            DatagramPacket p = new DatagramPacket(new byte[1024], 1024);
            r.receive(p);
            System.out.println("got " + new String(p.getData(), 0, p.getLength()) + " from " + p.getAddress().getHostAddress() + ":" + p.getPort());
        }
    }
}
