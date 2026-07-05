#include <bits/stdc++.h>
using namespace std;
string s, t;
int n, m, cnt;
int main() {
	freopen("chk.in", "r", stdin);
	freopen("chk.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> s >> t, n = s.size(), m = t.size();
	assert(n <= m);
	for(int i = 0; i + n <= m; i++) {
		bool fl = 1;
		for(int j = i; j < i + n; j++)
			if(t[j] != s[j - i]) {
				fl = 0;
				break;
			}
		if(fl)
			goto f;
	}
	assert(0);
	f:;
	for(int i = 0; i < m; i++) {
		string tmp;
		for(int j = i; j < m; j++) {
			tmp += t[j];
			if(tmp >= s)
				break;
			cnt++;
		}
	}
	cout << cnt;
	return 0;
}