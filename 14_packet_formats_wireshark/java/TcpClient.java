import java.net.*;

// TCP client for the Wireshark packet-format demo (connect = three-way handshake SYN, SYN-ACK, ACK)
public class TcpClient {
    public static void main(String[] a) throws Exception {
        try (Socket s = new Socket("127.0.0.1", 5006)) {
            s.getOutputStream().write("Hello from CN Lab".getBytes());
            byte[] buf = new byte[100];
            int n = s.getInputStream().read(buf);
            System.out.println(new String(buf, 0, Math.max(n, 0)));
        }
    }
}
