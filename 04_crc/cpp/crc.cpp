#include <iostream>
using namespace std;

string bitDivision(string data, string divisor) {
    int n = divisor.length();

    for (int i = 0; i + n <= (int)data.length(); i++) {
        if (data[i] == '1') {
            for(int j = 0; j < n; j++) {
                data[i+j] = (data[i+j] == divisor[j]) ? '0' : '1';
            }
        }
    }

    return data;
}

int main() {

    string code, divisor;
    cout << "Enter the data bits" << endl;
    cin >> code;
    cout << "Enter the divisor" << endl;
    cin>> divisor;

    int r = divisor.length()-1;
    
    string apCode = code + string(r, '0');

    string result = bitDivision(apCode, divisor);

    string crc_bit = result.substr(result.length() - r);

    string transmit = code + crc_bit;

    cout << "CRC Bit: " << crc_bit << endl;
    cout << "Transmitted code: " << transmit << endl;

    string received; 
    cout << "Enter recieved bit: ";
    cin >> received;
    if (received.length() < divisor.length()) {      // FIX: too short to divide
        cout << "Received word is shorter than the divisor" << endl;
        return 0;
    }

    string check = bitDivision(received, divisor);
    string checkRem = check.substr(check.length() - r);

    int error = false;

    for(int k = 0; k < checkRem.length(); k++) {
        if(checkRem[k] == '1') {
            error = true;
            break;
        }
    }

    if(error) {
        cout << "Error Detected"<< endl;
    }
    else {
        cout << "No error found" << endl;
    }

    return 0;
}