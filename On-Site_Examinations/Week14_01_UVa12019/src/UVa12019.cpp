#include <iostream>
#include<string>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int days[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    string week[7] = {"Friday","Saturday","Sunday","Monday","Tuesday","Wednesday","Thursday"};
    while (n--) {
        int a, b;
        cin >> a >> b;
        int ans = b;
        for (int i = 1; i < a; i++) {
            ans += days[i];
        }
        cout << week[ans % 7] << "\n";
    }
    return 0;
}
