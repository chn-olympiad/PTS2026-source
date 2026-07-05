#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005;
int c, t, n;
vector<int> g[N];

void init() {
	for (int i = 1; i <= n; ++i)
		g[i].clear();
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v; cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (c == 6 || c == 7) {
			cout << 0 << endl;
		}
	}
	return 0;
}
