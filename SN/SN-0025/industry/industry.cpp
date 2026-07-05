#include <bits/stdc++.h>
#define int long long
using namespace std;
using ll = long long;

const int N = 1e5+10;
vector<int> e[N];
int c, n;

void case1() {
	// มฆฝ฿มห 
	int rt = 0;
	for (int i=1; i<=n; ++i) if (deg[i] == n - 1) rt = i;
	int m;
	cin >> m;
	while (m--) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (s == t) {
			cout << 1 << '\n';
		} else if (s == rt && ox == 0) {
			int oo = 1;
			if (ox) oo *= 2;
			if (oy) oo *= 2;
			cout << oo << '\n';
		} else {
			int oo = 1;
			if (ox) oo *= 3;
			if (oy) oo *= 3;
			cout << oo << '\n';
		}
	}
} 

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> c >> n;
	for (int i=1; i<n; ++i) {
		int u, v; cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
		++deg[u]; ++deg[v];
	}
	if (c == 1) case1();
	return 0;
}

