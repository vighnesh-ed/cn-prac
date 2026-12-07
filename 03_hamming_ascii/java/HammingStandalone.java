import java.util.Scanner;

// Hamming(11,7) for one 7-bit ASCII character - same prompts and output as hamming_encoder_decoder.cpp
public class HammingStandalone {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter one ASCII character: ");
        char ch = sc.next().charAt(0);
        int m = 7, r = 0;
        while ((1 << r) < m + r + 1) r++;
        int n = m + r;
        int[] code = new int[32];
        int d = 0;
        for (int pos = 1; pos <= n; pos++)
            if ((pos & (pos - 1)) != 0) code[pos] = (ch >> d++) & 1;
        for (int i = 0; i < r; i++) {
            int p = 1 << i, x = 0;
            for (int pos = 1; pos <= n; pos++) if ((pos & p) != 0 && pos != p) x ^= code[pos];
            code[p] = x;
        }
        System.out.print("Hamming code sent     : ");
        for (int pos = n; pos >= 1; pos--) System.out.print(code[pos]);
        System.out.println();
        System.out.print("Flip which position (0 = none): ");
        int e = sc.nextInt();
        if (e >= 1 && e <= n) code[e] ^= 1;
        System.out.print("Hamming code received : ");
        for (int pos = n; pos >= 1; pos--) System.out.print(code[pos]);
        System.out.println();
        int syndrome = 0;
        for (int i = 0; i < r; i++) {
            int p = 1 << i, x = 0;
            for (int pos = 1; pos <= n; pos++) if ((pos & p) != 0) x ^= code[pos];
            if (x != 0) syndrome |= p;
        }
        if (syndrome == 0) System.out.println("Syndrome = 0 -> no error");
        else {
            System.out.println("Syndrome = " + syndrome + " -> error at position " + syndrome + " from the right");
            code[syndrome] ^= 1;
        }
        int value = 0, k = 0;
        for (int pos = 1; pos <= n; pos++) if ((pos & (pos - 1)) != 0) value |= code[pos] << k++;
        System.out.println("Recovered character   : " + (char) value);
    }
}
