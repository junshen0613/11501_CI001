#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main()
{
    int n;
    if (!(cin >> n))return 0;
    for (int i = 1; i <= n; i++) {
        int r;
        cin >> r;
        vector<int>s(r);
        for (int j = 0; j < r; j++) {
            cin >> s[j];
        }
        sort(s.begin(), s.end());
        int mid = s[r / 2];
        cout << "Case " << i << ": " << mid << "\n";
    }
    return 0;
}
