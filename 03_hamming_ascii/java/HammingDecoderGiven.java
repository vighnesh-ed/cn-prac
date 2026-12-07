import java.util.Scanner;

// Hamming decoder / corrector for a received code word. Same prompts and output as hamming_decoder_given.cpp.
// Bits are typed with spaces, e.g. for n=11:  1 0 0 1 0 0 1 0 1 0 0   (position 1 = rightmost bit)
public class HammingDecoderGiven {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter number of bits : ");
        int n = sc.nextInt();
        int[] bits = new int[n + 2];
        System.out.print("Enter the bits: ");
        for (int i = 1; i <= n; i++) bits[i] = sc.nextInt();

        int[] parityArr = new int[20]; int parityCount = 0;
        for (int p = 1; p <= n; p *= 2) {
            int parr = 0;
            for (int i = 1; i <= n; i++) {
                int pos = n - i + 1;                  // position counted from the right
                if ((pos & p) != 0) parr ^= bits[i];
            }
            parityArr[parityCount++] = parr;
        }
        for (int i = parityCount - 1; i >= 0; i--) System.out.print(parityArr[i]);
        int binary = 0;
        for (int i = 0; i < parityCount; i++) if (parityArr[i] != 0) binary += 1 << i;
        System.out.println();
        System.out.println("Error Position from the right= " + binary);
        int index = n - binary + 1;
        System.out.println("Error is at bit " + index + " from Left");
        if (index >= 1 && index <= n) bits[index] ^= 1;
        System.out.print("Corrected Hamming Code : ");
        for (int i = 1; i <= n; i++) System.out.print(bits[i] + " ");
        System.out.println();
    }
}
