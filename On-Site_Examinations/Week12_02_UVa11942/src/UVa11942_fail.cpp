#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;
int main()
{
    int n;
    cin >> n;
    cout << "Lumberjacks: " << "\n";
    while (n--) {
        int s[10] = {};
        for (int i = 0; i < 10; i++) {
            cin >> s[i];
        }
        bool flag = true;
        bool flag1 = true;
        for (int i = 0; i < 10; i++) {
            if (s[i] > s[i + 1]) {
                if (i < 9) {
                    flag = false;
                    break;
                }
            }
        }
        for (int i = 0; i < 10; i++) {
            if (s[i] < s[i + 1]) {
                if (i < 9) {
                    flag1 = false;
                    break;
                }
            }
        }
        if (flag) {
            cout << "Ordered";
        }
        else if (flag1) {
            cout << "Ordered";
        }
        else {
            cout << "Unordered";
        }
        flag = true;
        flag1 = true;
        if (n)cout << "\n";
;    }
    return 0;
}
