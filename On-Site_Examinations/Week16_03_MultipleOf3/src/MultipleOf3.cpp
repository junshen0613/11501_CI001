#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int main()
{
    int n;
    if (!(cin >> n))return 0;
    while (n--) {
        string s;
        cin >> s;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            sum += s[i] - '0';
        }
        if (sum % 3 == 1) {
            cout << "NO";
        }
        else {
            cout << "YES";
        }
        cout << "\n";
    }
    return 0;
}
