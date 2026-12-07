import java.io.*;
import java.net.*;
import java.util.Scanner;

public class TCPClient {

    private static final String SERVER_IP = "127.0.0.1";   // CHANGE to the server PC IP (ipconfig) when using two laptops, then recompile
    private static final int PORT = 5000;

    public static void main(String[] args) {

        System.out.println("===== TCP CLIENT =====");

        try (
            Socket socket = new Socket(SERVER_IP, PORT);

            DataInputStream in =
                    new DataInputStream(socket.getInputStream());

            DataOutputStream out =
                    new DataOutputStream(socket.getOutputStream());

            Scanner scanner = new Scanner(System.in)
        ) {

            System.out.println("Connected to server.");

            boolean running = true;

            while (running) {

                System.out.println();
                System.out.println("===== TCP PRACTICAL MENU =====");
                System.out.println("1. Say Hello");
                System.out.println("2. File Transfer");
                System.out.println("3. Arithmetic Calculator");
                System.out.println("4. Trigonometry Calculator");
                System.out.println("5. Exit");
                System.out.print("Enter your choice: ");

                int choice = scanner.nextInt();

                out.writeInt(choice);
                out.flush();

                switch (choice) {

                    case 1:
                        sayHello(scanner, in, out);
                        break;

                    case 2:
                        fileTransfer(scanner, in, out);
                        break;

                    case 3:
                        arithmeticCalculator(scanner, in, out);
                        break;

                    case 4:
                        trigonometryCalculator(scanner, in, out);
                        break;

                    case 5:
                        System.out.println(in.readUTF());
                        running = false;
                        break;

                    default:
                        System.out.println(in.readUTF());
                }
            }

        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    private static void sayHello(
            Scanner scanner,
            DataInputStream in,
            DataOutputStream out) throws IOException {

        scanner.nextLine();

        System.out.print("Enter message: ");
        String message = scanner.nextLine();

        out.writeUTF(message);
        out.flush();

        System.out.println("Server: " + in.readUTF());
    }

    private static void fileTransfer(
            Scanner scanner,
            DataInputStream in,
            DataOutputStream out) throws IOException {

        scanner.nextLine();

        System.out.print("Enter file path: ");
        String filePath = scanner.nextLine();

        File file = new File(filePath);

        if (!file.exists()) {
            System.out.println("File not found.");
            out.writeUTF("none");     // FIX: keep the protocol in step: name ...
            out.writeLong(0);         // ... and size 0
            out.flush();
            System.out.println("Server: " + in.readUTF());
            return;
        }

        out.writeUTF(file.getName());
        out.writeLong(file.length());

        try (FileInputStream fis = new FileInputStream(file)) {

            byte[] buffer = new byte[4096];
            int bytesRead;

            while ((bytesRead = fis.read(buffer)) != -1) {
                out.write(buffer, 0, bytesRead);
            }

            out.flush();
        }

        System.out.println("File sent successfully.");
        System.out.println("Server: " + in.readUTF());
    }

    private static void arithmeticCalculator(
            Scanner scanner,
            DataInputStream in,
            DataOutputStream out) throws IOException {

        System.out.print("Enter first number: ");
        double num1 = scanner.nextDouble();

        System.out.print("Enter second number: ");
        double num2 = scanner.nextDouble();

        System.out.print("Enter operator (+, -, *, /): ");
        String operator = scanner.next();

        out.writeDouble(num1);
        out.writeDouble(num2);
        out.writeUTF(operator);
        out.flush();

        System.out.println("Server: " + in.readUTF());
    }

    private static void trigonometryCalculator(
            Scanner scanner,
            DataInputStream in,
            DataOutputStream out) throws IOException {

        System.out.print("Enter function (sin/cos/tan): ");
        String function = scanner.next();

        System.out.print("Enter angle in degrees: ");
        double angle = scanner.nextDouble();

        out.writeUTF(function);
        out.writeDouble(angle);
        out.flush();

        System.out.println("Server: " + in.readUTF());
    }
}