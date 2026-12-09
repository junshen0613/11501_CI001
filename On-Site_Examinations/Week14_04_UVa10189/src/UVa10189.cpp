#include <iostream>
#include<vector>
using namespace std;
int main()
{
    int n, m, field = 1;
    int dx[8] = { -1,-1,-1,0,0,1,1,1 };
    int dy[8] = { -1,0,1,-1,1,-1,0,1 };
    while (cin >> n >> m && (n || m)) {
        if (field > 1)cout << "\n";
        vector<string> s(n);
        cout << "Field #" << field++ << ":\n";
        for (int i = 0; i < n; i++)cin >> s[i];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (s[i][j] == '*') {
                    cout << '*';
                }
                else {
                    int cnt = 0;
                    for (int d = 0; d < 8; d++) {
                        int ni = i + dx[d], nj = j + dy[d];
                        if (ni >= 0 && ni < n && nj >= 0 && nj < m && s[ni][nj] == '*') {
                            cnt++;
                        }
                    }
                    cout << cnt;
                }
            }
            cout << "\n";
        }
    }
    return 0;
}
