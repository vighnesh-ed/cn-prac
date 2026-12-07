import java.io.*;
import java.net.*;

// MULTITHREADED UDP chat CLIENT: main thread sends what you type, a second thread prints what arrives.
// Usage: java UDPChatClient <yourName> [serverIP=127.0.0.1] [port=5400]      type /quit to leave
public class UDPChatClient {
    public static void main(String[] args) throws Exception {
        String name = args.length > 0 ? args[0] : "user";
        String ip   = args.length > 1 ? args[1] : "127.0.0.1";
        int port    = args.length > 2 ? Integer.parseInt(args[2]) : 5400;
        DatagramSocket socket = new DatagramSocket();                 // random local port = our "address"
        InetAddress server = InetAddress.getByName(ip);

        Thread receiver = new Thread(() -> {                          // thread 2: receive
            try {
                while (true) {
                    DatagramPacket p = new DatagramPacket(new byte[1024], 1024);
                    socket.receive(p);
                    System.out.println(new String(p.getData(), 0, p.getLength()));
                }
            } catch (IOException e) { /* socket closed on quit */ }
        });
        receiver.setDaemon(true);
        receiver.start();

        send(socket, server, port, "JOIN|" + name);
        BufferedReader kb = new BufferedReader(new InputStreamReader(System.in));
        String line;
        while ((line = kb.readLine()) != null) {                      // thread 1 (main): send
            if (line.equalsIgnoreCase("/quit")) break;
            send(socket, server, port, "MSG|" + line);
        }
        send(socket, server, port, "QUIT");
        Thread.sleep(300);
        socket.close();
        System.out.println("[left chat]");
    }
    static void send(DatagramSocket s, InetAddress a, int port, String m) throws IOException {
        byte[] b = m.getBytes();
        s.send(new DatagramPacket(b, b.length, a, port));
    }
}
