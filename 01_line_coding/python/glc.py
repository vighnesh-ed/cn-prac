"""Line coding in Python - same menu and same output as glc.cpp.  Run: python3 glc.py
Writes <scheme>_waveform.svg in the current folder (open in a browser)."""
import sys

_buf = []
def tok():
    """Read one whitespace-separated token (like C++ cin >> x)."""
    while not _buf:
        line = sys.stdin.readline()
        if not line:
            raise EOFError
        _buf.extend(line.split())
    return _buf.pop(0)

def _map(data, table):
    out = ""
    for ch in data:
        if ch not in table:
            return "Invalid bits"
        out += table[ch]
    return out

def unipolar_nrz(d): return _map(d, {"1": "+V ", "0": "0 "})
def unipolar_rz(d):  return _map(d, {"1": "+V 0 ", "0": "0 0 "})
def polar_rz(d):     return _map(d, {"1": "+V/2 0 ", "0": "-V/2 0 "})
def manchester(d):   return _map(d, {"1": "-V +V ", "0": "+V -V "})

def polar_nrzl(d):
    print("0 for 0 -> 0")
    print("1 for 0 -> 1")
    print("Choose your convention")
    conv = int(tok())
    if conv == 0: return _map(d, {"1": "+V/2 ", "0": "-V/2 "})
    if conv == 1: return _map(d, {"1": "-V/2 ", "0": "+V/2 "})
    return "Invalid choice"

def polar_nrzi(d):                      # a 1 toggles the level, a 0 keeps it
    out, level = "", False
    for ch in d:
        if ch == "1": level = not level
        elif ch != "0": return "Invalid bit"
        out += "+V/2 " if level else "-V/2 "
    return out

def bipolar_ami(d):                     # 0 = 0 V, 1s alternate +V / -V
    out, flag = "", False
    for ch in d:
        if ch == "1":
            out += "-V " if flag else "+V "
            flag = not flag
        elif ch == "0": out += "0 "
        else: return "Invalid bits"
    return out

def diff_manchester(d):                 # always a mid-bit transition; a 0 adds a transition at the start
    print("Choose starting level")
    print("0. Start from L (-V)")
    print("1. Start from H (+V)")
    c = int(tok())
    if c not in (0, 1): return "Invalid choice"
    high, out = (c == 1), ""
    for ch in d:
        if ch == "0": high = not high
        elif ch != "1": return "Invalid bit"
        out += "+V " if high else "-V "
        high = not high
        out += "+V " if high else "-V "
    return out

LEVEL = {"+V": 1.0, "-V": -1.0, "+V/2": 0.5, "-V/2": -0.5, "0": 0.0}

def svg_waveform(bits, signal, name):
    levels = [LEVEL.get(t, 0.0) for t in signal.split()]
    n = len(levels)
    if n == 0 or not bits:
        print(f"Nothing to plot for {name} (invalid signal)."); return
    tpb = max(n // len(bits), 1)
    step, left, top, amp = 50, 60, 20, 90
    width, height, cy = left + n * step + 40, top + 2 * amp + 80, top + amp
    f = lambda v: str(int(v)) if float(v).is_integer() else str(v)
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" style="background:#ffffff;font-family:monospace;">',
         f'<text x="{left}" y="15" font-size="14" font-weight="bold">{name}</text>']
    for yy, col in ((cy - amp, "#eee"), (cy, "#ccc"), (cy + amp, "#eee")):
        o.append(f'<line x1="{left}" y1="{yy}" x2="{width}" y2="{yy}" stroke="{col}" stroke-width="1"/>')
    o.append(f'<text x="5" y="{cy - amp + 4}" font-size="12">+V</text>')
    o.append(f'<text x="5" y="{cy + 4}" font-size="12">0</text>')
    o.append(f'<text x="5" y="{cy + amp + 4}" font-size="12">-V</text>')
    x, y = left, cy - levels[0] * amp
    pts = f"{f(x)},{f(y)} "
    for lv in levels:
        y = cy - lv * amp
        pts += f"{f(x)},{f(y)} "
        x += step
        pts += f"{f(x)},{f(y)} "
    o.append(f'<polyline points="{pts}" fill="none" stroke="#2b6cb0" stroke-width="3" stroke-linejoin="round"/>')
    for b in range(len(bits)):
        bx = left + b * tpb * step
        o.append(f'<line x1="{bx}" y1="{top}" x2="{bx}" y2="{cy + amp + 20}" stroke="#bbb" stroke-dasharray="3,3" stroke-width="1"/>')
        o.append(f'<text x="{bx + (tpb * step) // 2 - 4}" y="{cy + amp + 40}" font-size="14" fill="#333">{bits[b]}</text>')
    lx = left + len(bits) * tpb * step
    o.append(f'<line x1="{lx}" y1="{top}" x2="{lx}" y2="{cy + amp + 20}" stroke="#bbb" stroke-dasharray="3,3" stroke-width="1"/>')
    o.append("</svg>")
    fn = name + "_waveform.svg"
    open(fn, "w").write("\n".join(o) + "\n")
    print(f'Waveform saved to "{fn}" -- open it in any browser to view.')

SCHEMES = {1: (unipolar_nrz, "unipolar_NRZ"), 2: (unipolar_rz, "unipolar_RZ"), 3: (polar_nrzl, "polar_NRZL"),
           4: (polar_nrzi, "polar_NRZI"), 5: (polar_rz, "polar_RZ"), 6: (bipolar_ami, "bipolar_AMI"),
           7: (manchester, "manchester"), 8: (diff_manchester, "diff_manchester")}

def main():
    print("Enter the bits")
    bits = tok()
    while True:
        for line in ("1. Unipolar NRZ", "2. Unipolar RZ", "3. Polar NRZ-L", "4. Polar NRZ-I", "5. Polar RZ",
                     "6. Bipolar AMI", "7. Manchester", "8. Differential Manchester", "9. Exit"):
            print(line)
        try: choice = int(tok())
        except EOFError: break
        if choice == 9:
            print("Exiting..."); break
        if choice in SCHEMES:
            fn, name = SCHEMES[choice]
            sig = fn(bits)
            print(sig)
            svg_waveform(bits, sig, name)

if __name__ == "__main__":
    main()
