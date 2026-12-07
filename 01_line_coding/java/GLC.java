import java.io.*;
import java.util.*;

// Line coding in Java - same menu and same output as glc.cpp.   javac GLC.java ; java GLC
// Writes <scheme>_waveform.svg in the current folder (open in a browser).
public class GLC {
    static Scanner sc = new Scanner(System.in);

    static String map(String d, String one, String zero) {
        StringBuilder sb = new StringBuilder();
        for (char c : d.toCharArray()) {
            if (c == '1') sb.append(one); else if (c == '0') sb.append(zero); else return "Invalid bits";
        }
        return sb.toString();
    }
    static String unipolarNRZ(String d) { return map(d, "+V ", "0 "); }
    static String unipolarRZ(String d)  { return map(d, "+V 0 ", "0 0 "); }
    static String polarRZ(String d)     { return map(d, "+V/2 0 ", "-V/2 0 "); }
    static String manchester(String d)  { return map(d, "-V +V ", "+V -V "); }

    static String polarNRZL(String d) {
        System.out.println("0 for 0 -> 0");
        System.out.println("1 for 0 -> 1");
        System.out.println("Choose your convention");
        int conv = sc.nextInt();
        if (conv == 0) return map(d, "+V/2 ", "-V/2 ");
        if (conv == 1) return map(d, "-V/2 ", "+V/2 ");
        return "Invalid choice";
    }
    static String polarNRZI(String d) {                  // a 1 toggles the level, a 0 keeps it
        StringBuilder sb = new StringBuilder(); boolean level = false;
        for (char c : d.toCharArray()) {
            if (c == '1') level = !level; else if (c != '0') return "Invalid bit";
            sb.append(level ? "+V/2 " : "-V/2 ");
        }
        return sb.toString();
    }
    static String bipolarAMI(String d) {                 // 0 = 0 V, 1s alternate +V / -V
        StringBuilder sb = new StringBuilder(); boolean flag = false;
        for (char c : d.toCharArray()) {
            if (c == '1') { sb.append(flag ? "-V " : "+V "); flag = !flag; }
            else if (c == '0') sb.append("0 ");
            else return "Invalid bits";
        }
        return sb.toString();
    }
    static String diffManchester(String d) {             // always a mid-bit transition; a 0 adds one at the start
        System.out.println("Choose starting level");
        System.out.println("0. Start from L (-V)");
        System.out.println("1. Start from H (+V)");
        int c = sc.nextInt();
        if (c != 0 && c != 1) return "Invalid choice";
        boolean high = (c == 1);
        StringBuilder sb = new StringBuilder();
        for (char ch : d.toCharArray()) {
            if (ch == '0') high = !high; else if (ch != '1') return "Invalid bit";
            sb.append(high ? "+V " : "-V ");
            high = !high;
            sb.append(high ? "+V " : "-V ");
        }
        return sb.toString();
    }

    static double level(String t) {
        switch (t) { case "+V": return 1; case "-V": return -1; case "+V/2": return 0.5; case "-V/2": return -0.5; default: return 0; }
    }
    static String f(double v) { return v == Math.rint(v) ? String.valueOf((long) v) : String.valueOf(v); }

    static void svg(String bits, String signal, String name) throws IOException {
        String[] toks = signal.trim().isEmpty() ? new String[0] : signal.trim().split("\\s+");
        int n = toks.length;
        if (n == 0 || bits.isEmpty()) { System.out.println("Nothing to plot for " + name + " (invalid signal)."); return; }
        int tpb = Math.max(n / bits.length(), 1);
        int step = 50, left = 60, top = 20, amp = 90;
        int width = left + n * step + 40, height = top + 2 * amp + 80, cy = top + amp;
        StringBuilder o = new StringBuilder();
        o.append("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" + width + "\" height=\"" + height + "\" style=\"background:#ffffff;font-family:monospace;\">\n");
        o.append("<text x=\"" + left + "\" y=\"15\" font-size=\"14\" font-weight=\"bold\">" + name + "</text>\n");
        int[] ys = {cy - amp, cy, cy + amp}; String[] cols = {"#eee", "#ccc", "#eee"};
        for (int i = 0; i < 3; i++)
            o.append("<line x1=\"" + left + "\" y1=\"" + ys[i] + "\" x2=\"" + width + "\" y2=\"" + ys[i] + "\" stroke=\"" + cols[i] + "\" stroke-width=\"1\"/>\n");
        o.append("<text x=\"5\" y=\"" + (cy - amp + 4) + "\" font-size=\"12\">+V</text>\n");
        o.append("<text x=\"5\" y=\"" + (cy + 4) + "\" font-size=\"12\">0</text>\n");
        o.append("<text x=\"5\" y=\"" + (cy + amp + 4) + "\" font-size=\"12\">-V</text>\n");
        o.append("<polyline points=\"");
        int x = left; double y = cy - level(toks[0]) * amp;
        o.append(x + "," + f(y) + " ");
        for (String t : toks) {
            y = cy - level(t) * amp;
            o.append(x + "," + f(y) + " ");
            x += step;
            o.append(x + "," + f(y) + " ");
        }
        o.append("\" fill=\"none\" stroke=\"#2b6cb0\" stroke-width=\"3\" stroke-linejoin=\"round\"/>\n");
        for (int b = 0; b < bits.length(); b++) {
            int bx = left + b * tpb * step;
            o.append("<line x1=\"" + bx + "\" y1=\"" + top + "\" x2=\"" + bx + "\" y2=\"" + (cy + amp + 20) + "\" stroke=\"#bbb\" stroke-dasharray=\"3,3\" stroke-width=\"1\"/>\n");
            o.append("<text x=\"" + (bx + (tpb * step) / 2 - 4) + "\" y=\"" + (cy + amp + 40) + "\" font-size=\"14\" fill=\"#333\">" + bits.charAt(b) + "</text>\n");
        }
        int lx = left + bits.length() * tpb * step;
        o.append("<line x1=\"" + lx + "\" y1=\"" + top + "\" x2=\"" + lx + "\" y2=\"" + (cy + amp + 20) + "\" stroke=\"#bbb\" stroke-dasharray=\"3,3\" stroke-width=\"1\"/>\n");
        o.append("</svg>\n");
        String fn = name + "_waveform.svg";
        try (FileWriter w = new FileWriter(fn)) { w.write(o.toString()); }
        System.out.println("Waveform saved to \"" + fn + "\" -- open it in any browser to view.");
    }

    public static void main(String[] args) throws Exception {
        System.out.println("Enter the bits");
        String bits = sc.next();
        String[] names = {"", "unipolar_NRZ", "unipolar_RZ", "polar_NRZL", "polar_NRZI", "polar_RZ", "bipolar_AMI", "manchester", "diff_manchester"};
        int choice;
        do {
            System.out.println("1. Unipolar NRZ"); System.out.println("2. Unipolar RZ"); System.out.println("3. Polar NRZ-L");
            System.out.println("4. Polar NRZ-I"); System.out.println("5. Polar RZ"); System.out.println("6. Bipolar AMI");
            System.out.println("7. Manchester"); System.out.println("8. Differential Manchester"); System.out.println("9. Exit");
            if (!sc.hasNextInt()) break;
            choice = sc.nextInt();
            String sig = null;
            switch (choice) {
                case 1: sig = unipolarNRZ(bits); break;
                case 2: sig = unipolarRZ(bits); break;
                case 3: sig = polarNRZL(bits); break;
                case 4: sig = polarNRZI(bits); break;
                case 5: sig = polarRZ(bits); break;
                case 6: sig = bipolarAMI(bits); break;
                case 7: sig = manchester(bits); break;
                case 8: sig = diffManchester(bits); break;
                case 9: System.out.println("Exiting..."); break;
            }
            if (sig != null) { System.out.println(sig); svg(bits, sig, names[choice]); }
        } while (choice != 9);
    }
}
