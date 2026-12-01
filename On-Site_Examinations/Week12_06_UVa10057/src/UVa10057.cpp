#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main()
{
    int n;
    while (cin >> n) {
        vector<int>s(n);
        for (int i = 0; i < n; i++) {
            cin>>s[i];
        }
        sort(s.begin(), s.end());
        int min_mid = s[(n - 1) / 2];
        int max_mid = s[n / 2];
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] >= min_mid && s[i] <= max_mid) {
                count++;
            }
        }
        int total = max_mid - min_mid + 1;
        cout << min_mid << " " << count << " " << total << "\n";
    }
    return 0;
}
