#include <bits/stdc++.h>
using namespace std;
const int inf = 1e9;
string s;
int c, t, n, k, m;
int calc(string t) {
	bool fl = 1;
	for(int i = 0; i < m; i++) {
		for(int j = i; j < i + n; j++)
			if(t[j] != s[j - i])
				goto F;
		fl = 0;
		break;
		F:;
	}
	if(fl)
		return inf;
	int cnt = 0;
	for(int i = 0; i < m; i++) {
		string tmp;
		for(int j = i; j < m; j++) {
			tmp += t[j];
			if(tmp >= s)
				break;
			if(++cnt > k)
				return cnt;
		}
	}
	return cnt;
}
int main() {
	freopen("test.in", "r", stdin);
	freopen("test.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while(t--) {
		cin >> n >> k >> s;
		for(m = n; m <= 18; m++) {
			int mn = inf;
			for(int i = 0; i < (1 << m); i++) {
				string t;
				for(int j = 0; j < m; j++)
					t += '0' + (i >> j & 1);
				int tmp = calc(t);
				mn = min(mn, tmp);
				if(tmp == k) {
					for(int j = 0; j < m; j++)
						cout << (i >> j & 1);
					cout << '\n';
					goto f;
				}
			}
			if(mn > k) {
				cout << "Impossible\n";
				goto f;
			}
		}
		cout << "Impossible\n";
		f:;
	}
	return 0;
}