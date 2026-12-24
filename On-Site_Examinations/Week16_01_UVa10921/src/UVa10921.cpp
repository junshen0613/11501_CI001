#include <iostream>
#include <vector>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int main()
{
    
    string a;
    while (cin>>a) {
        for (int i = 0; i < a.size(); i++) {
            if (a[i] == '1') {
                cout << "1";
            }
            else if (a[i] == '0') {
                cout << "0";
            }
            else if (a[i] == '-') {
                cout << "-";
            }
            else if (a[i] == 'A' || a[i] == 'B' || a[i] == 'C') {
                cout << "2";
            }
            else if (a[i] == 'D' || a[i] == 'E' || a[i] == 'F') {
                cout << "3";
            }
            else if (a[i] == 'G' || a[i] == 'H' || a[i] == 'I') {
                cout << "4";
            }
            else if (a[i] == 'J' || a[i] == 'K' || a[i] == 'L') {
                cout << "5";
            }
            else if (a[i] == 'M' || a[i] == 'N' || a[i] == 'O') {
                cout << "6";
            }
            else if (a[i] == 'P' || a[i] == 'Q' || a[i] == 'R'|| a[i] == 'S') {
                cout << "7";
            }
            else if (a[i] == 'T' || a[i] == 'U' || a[i] == 'V') {
                cout << "8";
            }
            else if (a[i] == 'W' || a[i] == 'X' || a[i] == 'Y' || a[i] == 'Z') {
                cout << "9";
            }
        }
        cout << "\n";
    }
    return 0;
}
