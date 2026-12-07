import java.io.*;
import java.net.*;
import java.util.Scanner;

// TCP calculator CLIENT with a menu: 1 = arithmetic (part a), 2 = trigonometry (part b), 0 = exit.
// Usage: java CalcClient [serverIP=127.0.0.1] [port=5100]
public class CalcClient {
    public static void main(String[] args) throws Exception {
        String ip = args.length > 0 ? args[0] : "127.0.0.1";
        int port  = args.length > 1 ? Integer.parseInt(args[1]) : 5100;
        Scanner sc = new Scanner(System.in);
        try (Socket s = new Socket(ip, port);
             BufferedReader in = new BufferedReader(new InputStreamReader(s.getInputStream()));
             PrintWriter out = new PrintWriter(s.getOutputStream(), true)) {
            System.out.println("Connected to " + ip + ":" + port);
            while (true) {
                System.out.print("\n1) Arithmetic  2) Trigonometry  0) Exit : ");
                if (!sc.hasNextLine()) break;
                String c = sc.nextLine().trim();
                if (c.equals("0")) { out.println("EXIT"); break; }
                String req;
                if (c.equals("1")) {
                    System.out.print("Operation (ADD SUB MUL DIV MOD POW): ");
                    String op = sc.nextLine().trim();
                    System.out.print("First number : "); String x = sc.nextLine().trim();
                    System.out.print("Second number: "); String y = sc.nextLine().trim();
                    req = op + " " + x + " " + y;
                } else if (c.equals("2")) {
                    System.out.print("Function (SIN COS TAN ASIN ACOS ATAN): ");
                    String f = sc.nextLine().trim();
                    System.out.print("Value (degrees for SIN/COS/TAN): "); String x = sc.nextLine().trim();
                    req = f + " " + x;
                } else { System.out.println("Invalid choice."); continue; }
                out.println(req);
                System.out.println("Server replied: " + in.readLine());
            }
        }
        System.out.println("Disconnected.");
    }
}
