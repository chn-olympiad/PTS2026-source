#include<bits/stdc++.h>
using namespace std;
string s;
int lstans = 0;
void getnum() {
	int n = s.length();
	int ans = 0;
	for (int l = 0; l < n; l++) {
		for (int r = l; r < n; r++) {
			for (int g = 0; g < r - l + 1; g++) {
				if (s[l + g] < s[g]) {
					ans++;
					break;
				}
				if (s[l + g] > s[g])break;
			}
		}
	}
	cout << s << ":" << ans << " C:" << ans - lstans << '\n';
	lstans = ans;
}
signed main() {
	cin >> s;
	while (1) {
		char op1, op2;
		cin >> op1 >> op2;
		if (op1 == 'f')s = op2 + s;
		else s = s + op2;
//		cout<<s<<' '<<s;
		getnum();
	}
}