import java.io.*;
import java.net.*;

public class TCPServer {

    private static final int PORT = 5000;

    public static void main(String[] args) {

        System.out.println("===== TCP SERVER =====");

        try (ServerSocket serverSocket = new ServerSocket(PORT)) {

            System.out.println("Server started.");
            System.out.println("Waiting for client on port " + PORT + "...");

            try (Socket socket = serverSocket.accept()) {

                System.out.println("Client connected: "
                        + socket.getInetAddress());

                DataInputStream in =
                        new DataInputStream(socket.getInputStream());

                DataOutputStream out =
                        new DataOutputStream(socket.getOutputStream());

                boolean running = true;

                while (running) {

                    int choice = in.readInt();

                    switch (choice) {

                        case 1:
                            String clientMessage = in.readUTF();
                            System.out.println("Client says: " + clientMessage);

                            out.writeUTF(
                                "Hello Client! Message received by Server.");
                            out.flush();
                            break;

                        case 2:
                            receiveFile(in);
                            out.writeUTF("File received successfully by Server.");
                            out.flush();
                            break;

                        case 3:
                            arithmeticCalculator(in, out);
                            break;

                        case 4:
                            trigonometryCalculator(in, out);
                            break;

                        case 5:
                            System.out.println("Client requested exit.");
                            out.writeUTF("Connection closed.");
                            out.flush();
                            running = false;
                            break;

                        default:
                            out.writeUTF("Invalid choice.");
                            out.flush();
                    }
                }
            }

        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    private static void receiveFile(DataInputStream in)
            throws IOException {

        String fileName = in.readUTF();
        long fileSize = in.readLong();

        File outputFile = new File("received_" + fileName);

        try (FileOutputStream fos = new FileOutputStream(outputFile)) {

            byte[] buffer = new byte[4096];
            long totalReceived = 0;

            while (totalReceived < fileSize) {

                int bytesToRead =
                        (int) Math.min(buffer.length,
                                fileSize - totalReceived);

                int bytesRead =
                        in.read(buffer, 0, bytesToRead);

                if (bytesRead == -1) {
                    throw new EOFException(
                        "Connection closed during file transfer.");
                }

                fos.write(buffer, 0, bytesRead);
                totalReceived += bytesRead;
            }
        }

        System.out.println("File received: " + outputFile.getName());
        System.out.println("File size: " + fileSize + " bytes");
    }

    private static void arithmeticCalculator(
            DataInputStream in,
            DataOutputStream out) throws IOException {

        double num1 = in.readDouble();
        double num2 = in.readDouble();
        String operator = in.readUTF();

        double result;

        switch (operator) {
            case "+":
                result = num1 + num2;
                break;

            case "-":
                result = num1 - num2;
                break;

            case "*":
                result = num1 * num2;
                break;

            case "/":
                if (num2 == 0) {
                    out.writeUTF("Error: Division by zero.");
                    out.flush();
                    return;
                }
                result = num1 / num2;
                break;

            default:
                out.writeUTF("Invalid arithmetic operator.");
                out.flush();
                return;
        }

        out.writeUTF("Result = " + result);
        out.flush();
    }

    private static void trigonometryCalculator(
            DataInputStream in,
            DataOutputStream out) throws IOException {

        String function = in.readUTF();
        double angle = in.readDouble();

        double radians = Math.toRadians(angle);
        double result;

        switch (function.toLowerCase()) {
            case "sin":
                result = Math.sin(radians);
                break;

            case "cos":
                result = Math.cos(radians);
                break;

            case "tan":
                result = Math.tan(radians);
                break;

            default:
                out.writeUTF("Invalid trigonometric function.");
                out.flush();
                return;
        }

        out.writeUTF(
            function + "(" + angle + " degrees) = " + result);
        out.flush();
    }
}