#include <bits/stdc++.h>
//#define int long long
using namespace std;
using ll = long long;

namespace A {

int n, m;
string s;

string trans(int k, int t) {
	string u;
	for (int i=k-1; i>=0; --i) u += char(((t>>i)&1) + '0');
	return u;
}

bool check(string t) {
	int p = 0;
	for (char ch : t) {
		if (p < n && s[p] == ch) ++p;
	} if (p < n) return 0;
	int u = t.size(), cnt = 0;
	for (int i=0; i<u; ++i) for (int j=i; j<u; ++j) {
		if (t.substr(i, j - i + 1) < s) ++cnt;
	} return cnt == m;
}

void solve() {
	cin >> n >> m;
	cin >> s;
	for (int k=n; k<=15; ++k) {
		for (int t=0; t<(1<<k); ++t) {
			if (check(trans(k, t))) return cout << trans(k, t) << '\n', void();
		}
	}
	cout << "Impossible\n";
}

}


signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	if (1 <= c && c <= 3) {
		while (T--) {
			A::solve();
		}
	}

	return 0;
}


