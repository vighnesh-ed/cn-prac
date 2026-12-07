import java.io.*;
import java.net.*;

// TCP file SENDER (client).   Usage: java FileClient <file> [serverIP=127.0.0.1] [port=5200]
//   part (a) audio : java FileClient files/sample.wav     (or files/sample.mp3)
//   part (b) video : java FileClient files/sample.mp4
public class FileClient {
    public static void main(String[] args) throws Exception {
        if (args.length < 1) { System.out.println("Usage: java FileClient <file> [serverIP] [port]"); return; }
        File f = new File(args[0]);
        String ip = args.length > 1 ? args[1] : "127.0.0.1";
        int port  = args.length > 2 ? Integer.parseInt(args[2]) : 5200;
        if (!f.isFile()) { System.out.println("File not found: " + f.getAbsolutePath()); return; }
        try (Socket s = new Socket(ip, port);
             DataOutputStream out = new DataOutputStream(new BufferedOutputStream(s.getOutputStream()));
             DataInputStream in = new DataInputStream(s.getInputStream());
             FileInputStream fi = new FileInputStream(f)) {
            out.writeUTF(f.getName());
            out.writeLong(f.length());
            byte[] buf = new byte[4096];
            int n; long sent = 0;
            while ((n = fi.read(buf)) > 0) { out.write(buf, 0, n); sent += n; }
            out.flush();
            System.out.println("Sent " + f.getName() + " (" + sent + " bytes). Server says: " + in.readUTF());
        }
    }
}
