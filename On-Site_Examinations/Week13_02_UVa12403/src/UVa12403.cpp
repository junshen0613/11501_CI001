#include <iostream>
using namespace std;

int main()
{
	int n;
	if (!(cin >> n))return 0;
	int sum = 0;
	for (int i = 0; i < n; i++) {
		string s1, s2;
		cin >> s1 ;
		if (s1 == "donate") {
			cin >> s2;
			int num = 0;
			for (int j = 0; j < s2.size(); j++) {
				num = num * 10 + (s2[j] - '0');
			}
			sum += num;
		}
		else if (s1 == "report") {
			cout << sum << "\n";
		}
	}
	return 0;
}
