#include <iostream>
#include <vector>
#include<string>
#include<algorithm>
using namespace std;

int main()
{
    long long s[100000] = { 0 };
    string n;
    int cs = 1;
    while (cin >> n) {
        for (int i = 0; i < n.size(); i++) {
            int x = n[i] - '0';
            s[i] = x;
        }
        int q;
        cin >> q;
        cout << "Case " << cs << ":\n";
        while (q--) {
            int a, b;
            bool ok = true;
            cin >> a >> b;
            int large = max(a, b);
            int small = min(a, b);
            for (int i = small; i < large; i++) {
                if (s[i] != s[i + 1]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                cout << "Yes\n";
            }
            else {
                cout << "No\n";
            }
        }
        cs++;
    }
    return 0;
}
