#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    long long x;
    vector<long long>s;
    while (cin >> x) {
        auto it = lower_bound(s.begin(), s.end(), x);
        s.insert(it, x);
        
        size_t n= s.size();
        if (n % 2 != 0) {
            cout << s[n / 2] << "\n";
        }
        else {
            cout << (s[n / 2 - 1] + s[n / 2]) / 2 << "\n";
        }
    }
    return 0;
}
