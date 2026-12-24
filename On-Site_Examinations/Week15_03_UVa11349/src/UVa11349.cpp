#include <iostream>
#include <vector>
using namespace std;
int main()
{
    int n;
    if (!(cin >> n))return 0;
    for (int cs = 1; cs <= n; cs++) {
        char a, b;
        int c;
        cin >> a >> b >> c;
        vector<vector<long long>>m(c,vector<long long>(c));
        bool issym = true;
        for (int i = 0; i < c; i++) {
            for (int j = 0; j < c; j++) {
                cin >> m[i][j];
                if (m[i][j] < 0) {
                    issym = false;
                }
            }
        }
        for (int i = 0; i < c&&issym; i++) {
            for (int j = 0; j < c; j++) {
                if (m[i][j] != m[c - 1 - i][c - 1 - j]) {
                    issym = false;
                    break;
                }
            }
        }
        if (issym) {
            cout << "Test #" << cs << ": Symmetric.\n";
        }
        else {
            cout << "Test #" << cs << ": Non-symmetric.\n";
        }
    }
    return 0;
}
