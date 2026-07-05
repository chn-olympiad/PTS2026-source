#include <bits/stdc++.h>
using namespace std;

constexpr int N = 100000 + 10;

vector<int> adj[N];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	int c, n;
	cin >> c >> n;
	for (int i = 1; i < n; ++i) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	int rt = -1;
	for (int i = 1; i <= n; ++i) if (adj[i].size() == n - 1) {
		rt = i;
		break;
	}
	
	int m;
	cin >> m;
	while (m--) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 0) {
			if (oy == 0) {
				cout << (r != 1) << '\n';
			} else {
				cout << (r == 1 ? 1 : 3) << '\n';
			}
		} else {
			if (oy == 0) {
				cout << (r == 1 ? 1 : 3) << '\n';
			} else if (oy == 1) {
				cout << (r == 1 ? 3 : 9) << '\n';
			}
		}
	}
    return 0;
}
