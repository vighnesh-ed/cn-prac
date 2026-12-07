import java.net.*;
import java.util.*;
import java.util.concurrent.*;

// MULTITHREADED UDP chat SERVER. UDP has no connections, so the server remembers each client's (IP, port).
// Main thread receives datagrams; a thread pool processes them and broadcasts to everybody else.
// Protocol (text datagrams):  JOIN|name   MSG|text   QUIT
// Usage: java UDPChatServer [port=5400]
public class UDPChatServer {
    static final Map<SocketAddress, String> clients = new ConcurrentHashMap<>();   // address -> name

    public static void main(String[] args) throws Exception {
        int port = args.length > 0 ? Integer.parseInt(args[0]) : 5400;
        DatagramSocket socket = new DatagramSocket(port);
        ExecutorService pool = Executors.newFixedThreadPool(4);
        System.out.println("UDP chat server listening on UDP " + port);
        while (true) {
            DatagramPacket p = new DatagramPacket(new byte[1024], 1024);
            socket.receive(p);
            String text = new String(p.getData(), 0, p.getLength());
            SocketAddress from = p.getSocketAddress();
            pool.submit(() -> process(socket, from, text));   // worker thread handles this datagram
        }
    }

    static void process(DatagramSocket socket, SocketAddress from, String text) {
        String[] f = text.split("\\|", 2);
        switch (f[0]) {
            case "JOIN":
                clients.put(from, f[1]);
                System.out.println(f[1] + " joined from " + from + "  (online: " + clients.size() + ")");
                broadcast(socket, "*** " + f[1] + " joined ***", from);
                break;
            case "MSG": {
                String name = clients.get(from);
                if (name == null) { send(socket, "Send JOIN|yourname first.", from); break; }
                System.out.println("[" + name + "] " + f[1]);
                broadcast(socket, name + ": " + f[1], from);
                break;
            }
            case "QUIT": {
                String name = clients.remove(from);
                if (name != null) { System.out.println(name + " left  (online: " + clients.size() + ")"); broadcast(socket, "*** " + name + " left ***", from); }
                break;
            }
        }
    }

    static void broadcast(DatagramSocket s, String msg, SocketAddress except) {
        for (SocketAddress a : clients.keySet()) if (!a.equals(except)) send(s, msg, a);
    }

    static void send(DatagramSocket s, String msg, SocketAddress to) {
        try { byte[] b = msg.getBytes(); s.send(new DatagramPacket(b, b.length, to)); } catch (Exception e) { System.out.println("send failed: " + e); }
    }
}
