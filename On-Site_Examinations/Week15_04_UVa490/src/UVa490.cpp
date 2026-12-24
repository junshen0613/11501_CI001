#include <iostream>
#include <vector>
#include<string>
#include<algorithm>
using namespace std;
int main()
{
    vector<string>lines;
    string s;
    int maxline = 0;
    while (getline(cin, s)) {
        lines.push_back(s);
        if ((int)s.size() > maxline) {
            maxline = s.size();
        }
    }
    for (int j = 0; j < maxline; j++) {
        for (int i = (int)lines.size() - 1; i >= 0; i--) {
            if (j < lines[i].size()) {
                cout << lines[i][j];
            }
            else {
                cout << ' ';
            }
        }
        cout << "\n";
    }
    return 0;
}
