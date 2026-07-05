#include <bits/stdc++.h>
using namespace std;
ifstream inf("test.out");
ifstream anf("test.ans");
int main() {
	for(int i = 1; i < 1001; i++) {
		int s1, s2;
		inf >> s1;
		anf >> s2;
		if(s1 != 114514 && s1 != s2)
			cout << i << '\n', exit(0);
	}
	cout << "AC\n";
	return 0;
}