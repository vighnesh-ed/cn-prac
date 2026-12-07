import java.io.*;
import java.net.*;

// TCP file RECEIVER (server). Works for ANY file type: audio, video, text, image...
// Protocol: client sends  file name (UTF)  ->  file size (long)  ->  raw bytes.  Server replies "OK <bytes>".
// Usage: java FileServer [port=5200]      Saved into ./received/
public class FileServer {
    public static void main(String[] args) throws Exception {
        int port = args.length > 0 ? Integer.parseInt(args[0]) : 5200;
        new File("received").mkdirs();
        try (ServerSocket ss = new ServerSocket(port)) {
            System.out.println("File server listening on TCP " + port);
            while (true) {
                try (Socket s = ss.accept();
                     DataInputStream in = new DataInputStream(new BufferedInputStream(s.getInputStream()));
                     DataOutputStream out = new DataOutputStream(s.getOutputStream())) {
                    String name = new File(in.readUTF()).getName();          // getName() strips any path (safety)
                    long size = in.readLong();
                    System.out.println("Receiving " + name + " (" + size + " bytes) from " + s.getInetAddress());
                    long got = 0;
                    try (FileOutputStream fo = new FileOutputStream("received/received_" + name)) {
                        byte[] buf = new byte[4096];
                        while (got < size) {
                            int n = in.read(buf, 0, (int) Math.min(buf.length, size - got));
                            if (n < 0) break;
                            fo.write(buf, 0, n);
                            got += n;
                        }
                    }
                    System.out.println("Saved received/received_" + name + "  (" + got + " bytes)" + (got == size ? "  COMPLETE" : "  INCOMPLETE"));
                    out.writeUTF("OK " + got);
                }
            }
        }
    }
}
