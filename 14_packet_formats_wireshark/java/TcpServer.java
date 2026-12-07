import java.io.*;
import java.net.*;

// TCP server for the Wireshark packet-format demo (port 5006). Capture: tcp.port == 5006 -> SYN, SYN-ACK, ACK, data, FIN
public class TcpServer {
    public static void main(String[] a) throws Exception {
        try (ServerSocket srv = new ServerSocket(5006, 1, InetAddress.getByName("127.0.0.1"))) {
            System.out.println("TCP server waiting on 127.0.0.1:5006 ...");
            try (Socket c = srv.accept()) {
                byte[] buf = new byte[100];
                int n = c.getInputStream().read(buf);
                System.out.println("got " + new String(buf, 0, Math.max(n, 0)));
                c.getOutputStream().write("ack from server".getBytes());
            }
        }
    }
}
