import java.io.*;
import java.net.*;
import java.util.*;
import java.util.concurrent.*;

// MULTITHREADED TCP chat SERVER: one thread per client; every message is broadcast to all other clients.
// Usage: java ChatServer [port=5300]
public class ChatServer {
    static final Map<String, PrintWriter> clients = new ConcurrentHashMap<>();   // name -> output stream

    public static void main(String[] args) throws Exception {
        int port = args.length > 0 ? Integer.parseInt(args[0]) : 5300;
        try (ServerSocket ss = new ServerSocket(port)) {
            System.out.println("Chat server listening on TCP " + port);
            while (true) {
                Socket s = ss.accept();                       // main thread only accepts...
                new Thread(() -> handle(s)).start();          // ...and hands each client to its own thread
            }
        }
    }

    static void handle(Socket s) {
        String name = null;
        try (BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
             PrintWriter out = new PrintWriter(s.getOutputStream(), true)) {
            out.println("Enter your name:");
            name = in.readLine();
            if (name == null || name.isBlank() || clients.containsKey(name)) { out.println("Name invalid or taken."); return; }
            clients.put(name, out);
            System.out.println(name + " joined from " + s.getInetAddress() + "  (online: " + clients.size() + ")");
            broadcast("*** " + name + " joined the chat ***", name);
            String line;
            while ((line = in.readLine()) != null) {
                if (line.equalsIgnoreCase("/quit")) break;
                System.out.println("[" + name + "] " + line);
                broadcast(name + ": " + line, name);
            }
        } catch (IOException e) {
            System.out.println("Connection error with " + name + ": " + e.getMessage());
        } finally {
            if (name != null && clients.remove(name) != null) {
                System.out.println(name + " left  (online: " + clients.size() + ")");
                broadcast("*** " + name + " left the chat ***", name);
            }
            try { s.close(); } catch (IOException ignored) {}
        }
    }

    static void broadcast(String msg, String except) {
        for (Map.Entry<String, PrintWriter> e : clients.entrySet())
            if (!e.getKey().equals(except)) e.getValue().println(msg);
    }
}
