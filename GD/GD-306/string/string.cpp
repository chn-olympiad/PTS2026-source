#include<bits/stdc++.h>
#define int long long
using namespace std;
int C, T;
int n, k, m;
string s;
bool check(string s, string t) {
	bool bl1 = 0;
	int cnt = 0;
	for (int l = 1; l <= m; l++) {
		string now = "";
		for (int r = l; r <= m; r++) {
			now += t[r - 1];
			if (now == s) bl1 = 1;
			if (now < s) cnt++;
		}
	}
	if (!bl1) return 0;
	if (cnt != k) return 0;
	return 1;
}
void solve() {
	cin >> n >> k;
	cin >> s;
	if (C > 3) {
		printf("Impossible\n");
		return ;
	}
	for (int i = 1; i <= 15; i++) {
		m = i;
		for (int j = 0; j < (1ll << m); j++) {
			string t = "";
			for (int p = 1; p <= m; p++) {
				if (j & (1ll << (p - 1))) t += "1";
				else t += "0";
			}
			if (check(s, t)) {
				cout << t << "\n";
				return ;
			}
		}
	}
	printf("Impossible\n");
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> T;
	while (T--) {
		solve();
	}
}
