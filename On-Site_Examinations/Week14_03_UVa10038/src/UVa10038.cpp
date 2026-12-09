#include <iostream>
#include<vector>
#include<cmath>
#include<algorithm>

using namespace std;
int main()
{
    int n;
    while (cin >> n) {
        vector<int>s(n);
        vector<int>s1(n);
        for (int i = 0; i < n; i++) {
            cin >> s[i];
        }
        for (int i = 1; i < n; i++) {
            int ans = abs(s[i] - s[i - 1]);
            s1[i] = ans;
        }
        sort(s1.begin(), s1.end());
        bool ok = true;
        for (int i = 1; i < n; i++) {
            if (s1[i] != i) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            cout << "Not jolly\n";
        }
        else {
            cout << "Jolly\n";
        }
        ok = true;
    }
    return 0;
}
