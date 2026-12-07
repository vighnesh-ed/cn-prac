import java.io.*;
import java.net.*;

// MULTITHREADED TCP chat CLIENT: one thread reads the keyboard and sends, another thread prints what the server sends.
// Usage: java ChatClient [serverIP=127.0.0.1] [port=5300]       type /quit to leave
public class ChatClient {
    public static void main(String[] args) throws Exception {
        String ip = args.length > 0 ? args[0] : "127.0.0.1";
        int port  = args.length > 1 ? Integer.parseInt(args[1]) : 5300;
        Socket s = new Socket(ip, port);
        BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
        PrintWriter out = new PrintWriter(s.getOutputStream(), true);

        Thread receiver = new Thread(() -> {                    // thread 2: incoming messages
            try {
                String line;
                while ((line = in.readLine()) != null) System.out.println(line);
            } catch (IOException ignored) {}
            System.out.println("[connection closed]");
        });
        receiver.start();

        BufferedReader kb = new BufferedReader(new InputStreamReader(System.in));   // thread 1 (main): keyboard
        String line;
        while ((line = kb.readLine()) != null) {
            out.println(line);
            if (line.equalsIgnoreCase("/quit")) break;
        }
        receiver.join(1500);
        s.close();
    }
}
