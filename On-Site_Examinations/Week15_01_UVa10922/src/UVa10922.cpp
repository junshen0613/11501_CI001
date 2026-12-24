#include <iostream>
#include<vector>
#include<string>
using namespace std;
int main()
{
    string s;
    while (cin >> s && s != "0") {
        int sum = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            sum += s[i] - '0';
        }
        if (sum % 9 != 0) {
            cout << s << " is not a multiple of 9.\n";
            continue;
        }
        int degree = 1;
        while (sum > 9) {
            int nextsum = 0;
            while (sum > 0) {
                nextsum += sum % 10;
                sum /= 10;
            }
            sum = nextsum;
            degree++;
        }
        cout <<s<< " is a multiple of 9 and has 9-degree " << degree << ".\n";
    }
    return 0;
}
