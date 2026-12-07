import java.util.Scanner;

// CRC generator + checker - same prompts and output as crc.cpp
public class CRCStandalone {
    static String bitDivision(String data, String divisor) {
        char[] d = data.toCharArray(); int n = divisor.length();
        for (int i = 0; i + n <= d.length; i++)
            if (d[i] == '1')
                for (int j = 0; j < n; j++) d[i + j] = (d[i + j] == divisor.charAt(j)) ? '0' : '1';
        return new String(d);
    }
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.println("Enter the data bits");
        String code = sc.next();
        System.out.println("Enter the divisor");
        String divisor = sc.next();
        int r = divisor.length() - 1;
        String result = bitDivision(code + "0".repeat(r), divisor);
        String crcBit = result.substring(result.length() - r);
        System.out.println("CRC Bit: " + crcBit);
        System.out.println("Transmitted code: " + code + crcBit);
        System.out.print("Enter recieved bit: ");
        String received = sc.next();
        if (received.length() < divisor.length()) { System.out.println("Received word is shorter than the divisor"); return; }
        String check = bitDivision(received, divisor);
        System.out.println(check.substring(check.length() - r).contains("1") ? "Error Detected" : "No error found");
    }
}
