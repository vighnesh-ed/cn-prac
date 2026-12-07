#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

string uniPolar_RZ(string data) {
    string signal;
    int i = 0;
    while (i < data.size()){
        if(data[i] == '1') {
            signal += "+V 0 ";
        }
        else if(data[i] == '0') {
            signal += "0 0 ";
        }
        else {
            return "Invalid bits";
        }
        i++;
    }
    return signal;
}

string uniPolar_NRZ(string data) {
    string signal;
    int i = 0;
    while (i < data.size()){
        if(data[i] == '1') {
            signal += "+V ";
        }
        else if(data[i] == '0') {
            signal += "0 ";
        }
        else {
            return "Invalid bits";
        }
        i++;
    }
    return signal;
}

string polar_NRZL(string data) {
    string signal;
    int conv;
    cout<<"0 for 0 -> 0"<<endl;
    cout<<"1 for 0 -> 1"<<endl;
    cout<<"Choose your convention"<<endl;
    cin>>conv;
    if(conv == 0) {
        int i = 0;
        while (i < data.size()){
            if(data[i] == '1') {
                signal += "+V/2 ";
            }
            else if(data[i] == '0') {
                signal += "-V/2 ";
            }
            else {
                return "Invalid bits";
            }
            i++;
        }
        return signal;
    }
    else if(conv == 1) {
        int i = 0;
        while (i < data.size()){
            if(data[i] == '1') {
                signal += "-V/2 ";
            }
            else if(data[i] == '0') {
                signal += "+V/2 ";
            }
            else {
                return "Invalid bits";
            }
            i++;
        }
        return signal;
    }
    else {
        return "Invalid choice";
    }
}

string polar_NRZI(string data) {
    string signal;
    bool flag = false;   
    int i = 0;

    while(i < data.size()) {

        if(data[i] == '1') {
            flag = !flag;    
        }
        else if(data[i] != '0') {
            return "Invalid bit";
        }

        if(flag) {
            signal += "+V/2 ";
        }
        else {
            signal += "-V/2 ";
        }

        i++;
    }

    return signal;
}

string polar_RZ(string data) {
    string signal;
    int i = 0;
    while (i < data.size()){
        if(data[i] == '1') {
            signal += "+V/2 0 ";
        }
        else if(data[i] == '0') {
            signal += "-V/2 0 ";
        }
        else {
            return "Invalid bits";
        }
        i++;
    }
    return signal;
}

string bipolar_AMI(string data) {
    bool flag = false;
    string signal;
    int i = 0;
    while (i < data.size()){
        if(data[i] == '1' && flag) {
            signal += "-V ";
            flag = false;
        }
        else if(data[i] == '1' && !flag){
            signal += "+V ";
            flag = true;
        }
        else if(data[i] == '0') {
            signal += "0 ";
        }
        else {
            return "Invalid bits";
        }
        i++;
    }
    return signal;
}

string manchester(string data) {
    string signal;
    int i = 0;
    while (i < data.size()){
        if(data[i] == '1') {
            signal += "-V +V ";
        }
        else if(data[i] == '0') {
            signal += "+V -V ";
        }
        else {
            return "Invalid bits";
        }
        i++;
    }
    return signal;
}

string diff_manchester(string data) {
    string signal;
    bool high;
    int choice;

    cout << "Choose starting level\n";
    cout << "0. Start from L (-V)\n";
    cout << "1. Start from H (+V)\n";
    cin >> choice;

    if(choice == 0)
        high = false;
    else if(choice == 1)
        high = true;
    else
        return "Invalid choice";

    int i = 0;
    while(i < data.size()) {

        if(data[i] == '0') {
            high = !high; 
        }
        else if(data[i] != '1') {
            return "Invalid bit";
        }

        if(high)
            signal += "+V ";
        else
            signal += "-V ";

        high = !high;

        if(high)
            signal += "+V ";
        else
            signal += "-V ";

        i++;
    }

    return signal;
}

// ---------- Graphics: SVG waveform generator (no external library needed) ----------

// Maps signal tokens to numeric voltage levels for plotting.
double tokenToLevel(const string& tok) {
    if (tok == "+V") return 1.0;
    if (tok == "-V") return -1.0;
    if (tok == "+V/2") return 0.5;
    if (tok == "-V/2") return -0.5;
    if (tok == "0") return 0.0;
    return 0.0; // fallback
}

// Draws a step waveform as an SVG file and saves it to disk.
// bits      -> the original bit string (used for labeling under the waveform)
// signal    -> the space-separated level tokens returned by the encoding functions
// schemeName-> used both as the plot title and the output filename
void generateWaveformSVG(const string& bits, const string& signal, const string& schemeName) {
    // Tokenize the signal string into individual levels
    vector<double> levels;
    stringstream ss(signal);
    string tok;
    while (ss >> tok) {
        levels.push_back(tokenToLevel(tok));
    }

    int n = (int)levels.size();
    if (n == 0 || (int)bits.size() == 0) {
        cout << "Nothing to plot for " << schemeName << " (invalid signal).\n";
        return;
    }

    int tokensPerBit = n / (int)bits.size();
    if (tokensPerBit == 0) tokensPerBit = 1;

    const int stepWidth = 50;      // pixels per token
    const int leftMargin = 60;
    const int topMargin  = 20;
    const int amp        = 90;     // pixel amplitude for a full +V/-V swing
    const int width  = leftMargin + n * stepWidth + 40;
    const int height = topMargin + 2 * amp + 80; // extra room for bit labels at bottom
    const int centerY = topMargin + amp;

    string filename = schemeName + "_waveform.svg";
    ofstream out(filename);
    if (!out) {
        cout << "Could not create " << filename << "\n";
        return;
    }

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" style=\"background:#ffffff;font-family:monospace;\">\n";

    // Title
    out << "<text x=\"" << leftMargin << "\" y=\"15\" font-size=\"14\" font-weight=\"bold\">"
        << schemeName << "</text>\n";

    // Axis reference lines (+V, 0, -V)
    out << "<line x1=\"" << leftMargin << "\" y1=\"" << (centerY - amp)
        << "\" x2=\"" << width << "\" y2=\"" << (centerY - amp)
        << "\" stroke=\"#eee\" stroke-width=\"1\"/>\n";
    out << "<line x1=\"" << leftMargin << "\" y1=\"" << centerY
        << "\" x2=\"" << width << "\" y2=\"" << centerY
        << "\" stroke=\"#ccc\" stroke-width=\"1\"/>\n";
    out << "<line x1=\"" << leftMargin << "\" y1=\"" << (centerY + amp)
        << "\" x2=\"" << width << "\" y2=\"" << (centerY + amp)
        << "\" stroke=\"#eee\" stroke-width=\"1\"/>\n";

    out << "<text x=\"5\" y=\"" << (centerY - amp + 4) << "\" font-size=\"12\">+V</text>\n";
    out << "<text x=\"5\" y=\"" << (centerY + 4) << "\" font-size=\"12\">0</text>\n";
    out << "<text x=\"5\" y=\"" << (centerY + amp + 4) << "\" font-size=\"12\">-V</text>\n";

    // Step waveform polyline
    out << "<polyline points=\"";
    int x = leftMargin;
    double y = centerY - levels[0] * amp;
    out << x << "," << y << " ";
    for (int i = 0; i < n; i++) {
        y = centerY - levels[i] * amp;
        out << x << "," << y << " ";
        x += stepWidth;
        out << x << "," << y << " ";
    }
    out << "\" fill=\"none\" stroke=\"#2b6cb0\" stroke-width=\"3\" stroke-linejoin=\"round\"/>\n";

    // Bit boundary markers + bit labels
    for (int b = 0; b < (int)bits.size(); b++) {
        int bx = leftMargin + b * tokensPerBit * stepWidth;
        out << "<line x1=\"" << bx << "\" y1=\"" << topMargin
            << "\" x2=\"" << bx << "\" y2=\"" << (centerY + amp + 20)
            << "\" stroke=\"#bbb\" stroke-dasharray=\"3,3\" stroke-width=\"1\"/>\n";

        int labelX = bx + (tokensPerBit * stepWidth) / 2 - 4;
        out << "<text x=\"" << labelX << "\" y=\"" << (centerY + amp + 40)
            << "\" font-size=\"14\" fill=\"#333\">" << bits[b] << "</text>\n";
    }
    // Final boundary line
    int lastX = leftMargin + (int)bits.size() * tokensPerBit * stepWidth;
    out << "<line x1=\"" << lastX << "\" y1=\"" << topMargin
        << "\" x2=\"" << lastX << "\" y2=\"" << (centerY + amp + 20)
        << "\" stroke=\"#bbb\" stroke-dasharray=\"3,3\" stroke-width=\"1\"/>\n";

    out << "</svg>\n";
    out.close();

    cout << "Waveform saved to \"" << filename << "\" -- open it in any browser to view.\n";
}

int main() {
    string bits;
    cout<<"Enter the bits"<<endl;
    cin>>bits;
    
    int choice;
    
    do {
        cout<<"1. Unipolar NRZ"<<endl;
        cout<<"2. Unipolar RZ"<<endl;
        cout<<"3. Polar NRZ-L"<<endl;
        cout<<"4. Polar NRZ-I"<<endl;
        cout<<"5. Polar RZ"<<endl;
        cout<<"6. Bipolar AMI"<<endl;
        cout<<"7. Manchester" <<endl;
        cout<<"8. Differential Manchester"<<endl;
        cout<<"9. Exit"<<endl;
        
        cin>>choice;
        
        switch(choice) {
            case 1: {
                string sig = uniPolar_NRZ(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "unipolar_NRZ");
                break;
            }
            
            case 2: {
                string sig = uniPolar_RZ(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "unipolar_RZ");
                break;
            }
            
            case 3: {
                string sig = polar_NRZL(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "polar_NRZL");
                break;
            }
            
            case 4: {
                string sig = polar_NRZI(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "polar_NRZI");
                break;
            }
            
            case 5: {
                string sig = polar_RZ(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "polar_RZ");
                break;
            }
            
            case 6: {
                string sig = bipolar_AMI(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "bipolar_AMI");
                break;
            }
            
            case 7: {
                string sig = manchester(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "manchester");
                break;
            }
            
            case 8: {
                string sig = diff_manchester(bits);
                cout<<sig<<endl;
                generateWaveformSVG(bits, sig, "diff_manchester");
                break;
            }
            
            case 9: {
                cout<<"Exiting..."<<endl;
            }
        }
        
    }while (choice != 9);

    return 0;
}