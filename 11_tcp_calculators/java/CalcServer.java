import java.io.*;
import java.net.*;

// TCP calculator SERVER. Handles (a) arithmetic and (b) trigonometry. One request per line:
//   arithmetic :  ADD 12 5 | SUB 12 5 | MUL 12 5 | DIV 12 5 | MOD 12 5 | POW 2 10
//   trigonometry: SIN 30 | COS 60 | TAN 45 | ASIN 0.5 | ACOS 0.5 | ATAN 1      (angles in DEGREES)
// Usage: java CalcServer [port=5100]
public class CalcServer {
    public static void main(String[] args) throws Exception {
        int port = args.length > 0 ? Integer.parseInt(args[0]) : 5100;
        try (ServerSocket ss = new ServerSocket(port)) {
            System.out.println("Calculator server listening on TCP " + port);
            while (true) {
                try (Socket s = ss.accept();
                     BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
                     PrintWriter out = new PrintWriter(s.getOutputStream(), true)) {
                    System.out.println("Client connected: " + s.getInetAddress());
                    String line;
                    while ((line = in.readLine()) != null) {
                        if (line.equalsIgnoreCase("EXIT")) break;
                        String reply = compute(line);
                        System.out.println("Request: " + line + "  ->  " + reply);
                        out.println(reply);
                    }
                    System.out.println("Client disconnected.");
                }
            }
        }
    }

    static String compute(String line) {
        try {
            String[] t = line.trim().split("\\s+");
            String op = t[0].toUpperCase();
            double a = Double.parseDouble(t[1]);
            double b = t.length > 2 ? Double.parseDouble(t[2]) : 0;
            double r;
            switch (op) {
                case "ADD": r = a + b; break;
                case "SUB": r = a - b; break;
                case "MUL": r = a * b; break;
                case "DIV": if (b == 0) return "ERROR: division by zero"; r = a / b; break;
                case "MOD": if (b == 0) return "ERROR: division by zero"; r = a % b; break;
                case "POW": r = Math.pow(a, b); break;
                case "SIN": r = Math.sin(Math.toRadians(a)); break;
                case "COS": r = Math.cos(Math.toRadians(a)); break;
                case "TAN": if (Math.abs(a % 180) == 90) return "ERROR: tan undefined"; r = Math.tan(Math.toRadians(a)); break;
                case "ASIN": r = Math.toDegrees(Math.asin(a)); break;
                case "ACOS": r = Math.toDegrees(Math.acos(a)); break;
                case "ATAN": r = Math.toDegrees(Math.atan(a)); break;
                default: return "ERROR: unknown operation " + op;
            }
            if (Double.isNaN(r)) return "ERROR: invalid input";
            if (Math.abs(r) < 1e12) r = Math.round(r * 1e6) / 1e6;  // 6 decimals (also turns 6.1E-17 into 0); skipped for huge values (Math.round would overflow)
            return (r == Math.rint(r) && Math.abs(r) < 1e15) ? String.valueOf((long) r) : String.valueOf(r);
        } catch (Exception e) {
            return "ERROR: use  OP number [number]";
        }
    }
}
