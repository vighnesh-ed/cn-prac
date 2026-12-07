#include <iostream>
#include <cmath>
using namespace std;
 
int main()
{
    int n;
 
    cout << "Enter number of bits : ";
    cin >> n;
 
    int bits[n + 1];
 
    cout << "Enter the bits: ";
 
    for(int i = 1; i <= n; i++)
    {
        cin >> bits[i];
    }
 
    int ParityArr[20];
    int parityCount = 0;
 
 
    for(int p = 1; p <= n; p *= 2)
    {
        int parr = 0;
        for(int i = 1; i <= n; i++)
        {
 
            int pos = n - i + 1;
 
            if(pos & p)
            {
                parr ^= bits[i];
            }
        }
 
        ParityArr[parityCount++] = parr;
 
    }
 
 
 
    for(int i = parityCount - 1; i >= 0; i--)
        cout << ParityArr[i];
 
    int binary = 0;
 
    for(int i = 0; i < parityCount; i++)
    {
        if(ParityArr[i])
            binary += pow(2,i);
    }
    cout<<endl;
    cout << "Error Position from the right= " << binary<< endl;;
 
 
        int index = n - binary + 1;
 
        cout << "Error is at bit " << index << " from Left" << endl;;
 
        if (index >= 1 && index <= n) bits[index] ^= 1;     // guard: error position 0 means no error (index would be n+1)
 
        cout << "Corrected Hamming Code : ";
 
        for(int i = 1; i <= n; i++)
            cout << bits[i] << " ";
 
        cout << endl;
 
    return 0;
}