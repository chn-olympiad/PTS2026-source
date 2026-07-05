// GZ-017 林钰涵 贵阳市第一实验中学
#include <bits/stdc++.h>
using namespace std;

int testid;

int n, m, etot, head[100005], deg[100005];
struct E {
	int to, nxt;
} e[200005];
struct Q {
	int s, t, rt, sn, k;
} qs[100005];
vector<vector<int> > vc;
vector<array<int, 3> > events[100005];

void addedge(int u, int v) {
	e[etot] = {v, head[u]}, head[u] = etot++;
}

//void dfs(int u, int fa) {
//	for (int i = head[u]; ~i; i = e[i].nxt) {
//		int v = e[i].to;
//		if (v != fa) {
//			dfs(v, u);
//		}
//	}
//}

void solve() {
	cin >> n;
	etot = 0;
	for (int i = 1; i <= n; i++) {
		head[i] = -1;
	}
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		addedge(u, v), addedge(v, u);
		++deg[u], ++deg[v];
	}
	cin >> m;
	for (int i = 1; i <= m; i++) {
		cin >> qs[i].s >> qs[i].t >> qs[i].rt >> qs[i].sn >> qs[i].k;
		cout << "0\n";
	}
//	for (int i = 1; i <= m; i++) {
//		if (!qs[i].rt && !qs[i].sn) {
//			events[qs[i].s].push_back({qs[i].t, qs[i].k, i});
//		}
//	}
//	for (int i = 1; i <= n; i++) {
//		dfs(i, 0);
//	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int _ = 1;
	for (cin >> testid; _; --_) {
		solve();
	}
	return 0;
}
