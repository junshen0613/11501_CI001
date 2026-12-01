#include <iostream>
using namespace std;

int main()
{
	string s;
	int count = 0;
	while (cin >> s && s != "#") {
		if (s == "HELLO") {
			count++;
			cout << "Case " << count << ": ENGLISH" << "\n";
		}
		else if (s == "HOLA") {
			count++;
			cout << "Case " << count << ": SPANISH" << "\n";
		}
		else if (s=="HALLO") {
			count++;
			cout << "Case " << count << ": GERMAN" << "\n";
		}
		else if (s=="BONJOUR") {
			count++;
			cout << "Case " << count << ": FRENCH" << "\n";
		}
		else if (s=="CIAO") {
			count++;
			cout << "Case " << count << ": ITALIAN" << "\n";
		}
		else if (s=="ZDRAVSTVUJTE") {
			count++;
			cout << "Case " << count << ": RUSSIAN" << "\n";
		}
		else {
			count++;
			cout << "Case " << count << ": UNKNOWN" << "\n";
		}
	}
	return 0;
}
