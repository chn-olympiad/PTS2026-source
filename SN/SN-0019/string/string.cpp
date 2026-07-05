// xianshitieyizhongxue
#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 210;
int id;
int n, k;
string s, ss;


void bf() {
	for (int len = n; len <= 15; len++) {
		int mx = (1 << len) - 1;
		for (int sta = 0; sta <= mx; sta++) {
			string t = "?";
			for (int i = 0; i < len; i++) {
				if ((sta >> i) & 1) t += '1';
				else t += '0';
			}
			// s is a substring of t
			int flag = 0;
			for (int i = 1; i + n - 1 <= len; i++) {
				if (t.substr(i, n) == ss) flag = 1;
			}
			if (!flag) continue;
			// k substring of t is less than s
			int cnt = 0;
			for (int l = 1; l <= len; l++) {
				string tt;
				for (int r = l; r <= len; r++) {
					tt += t[r];
					if (tt < ss) cnt++;
				}
			}
			if (cnt == k) {
				cout << t.substr(1) << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}


void solve() {
	cin >> n >> k >> ss;
	s = '?' + ss;
	if (id <= 3) {
		bf();
		return;
	}
}


signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T;
	cin >> id >> T;
	while (T--) {
		solve();
	}
	return 0;
}
