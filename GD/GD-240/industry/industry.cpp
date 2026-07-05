#include <bits/stdc++.h>
#define rep(i,j,k) for(int i=(j); i <= (k); i++)
#define rrep(i,j,k) for(int i=(j); i >= (k); i--)
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int n;
vector<int> g[100005];
namespace sol1 {
vector<int> srk[2005]; 
int rnk[2005][2005];
int trnk[2005][2005];
int dep[2005], fa[2005], cnt[2005], tot;
struct ndwrpr {
	int x;
	ndwrpr(int y) {
		x = y;
	}
	int unwrap() {
		return x;
	}
	bool operator < (const ndwrpr &o) const {
		int k = min(srk[o.x].size(), srk[x].size()) - 1;
		rep(i, 0, k) {
			if (srk[o.x][i] == srk[x][i]) continue;
			return srk[x][i] > srk[o.x][i];
		}
		return 0;
	}
	bool operator == (const ndwrpr &o) const {
		return !(o < *this || *this < o);
	}
}; 
priority_queue<ndwrpr> pq; 

void dfs(int u, int f) {
	srk[u].push_back(-1);
	for (int v : g[u]) {
		if (v == f) continue;
		cnt[u]++;
		dep[v] = dep[u] + 1;
		fa[v] = u;
		dfs(v, u);
	}
	if (cnt[u] == 0) {
		pq.push(u);
	}
}

void solve() {
	rep(i, 1, n) {
		rep(j, 1, n) srk[j].clear();
		dep[i] = 1, fa[i] = 0, tot = 0;
		dfs(i, 0);
		ndwrpr lst(0);
		while (!pq.empty()) {
			ndwrpr x = pq.top();
			pq.pop(), tot++;
			if (lst.unwrap() != 0 && lst == x) {
				rnk[i][x.unwrap()] = rnk[i][lst.unwrap()];
			} else {
				rnk[i][x.unwrap()] = tot;
			}
			lst = x;
			if (x.unwrap() == i) continue;
 			cnt[fa[x.unwrap()]]--;
			srk[fa[x.unwrap()]].push_back(rnk[i][x.unwrap()]);
			if (cnt[fa[x.unwrap()]] == 0) {
				sort(srk[fa[x.unwrap()]].begin(), srk[fa[x.unwrap()]].end(), greater<int>());
				pq.push(fa[x.unwrap()]);
			} 
		}
		vector<int> v;
		rep(j, 1, n) v.push_back(j);
		sort(v.begin(), v.end(), [&](int a, int b) {
			return rnk[i][a] > rnk[i][b];
		});
		rep(j, 0, n-1) {
			if (j == 0 || rnk[i][v[j]] != rnk[i][v[j-1]]) {
				trnk[i][v[j]] = j+1;
			} else {
				trnk[i][v[j]] = trnk[i][v[j-1]];
			}
		}
	}
	int q;
	cin >> q;
	rep(i, 1, q) {
		int s, t, w, r;
		cin >> s >> t >> w >> w >> r;
		cout << (trnk[s][t] <= r) << endl;
	} 
}
}

namespace sol2 {
int dep[100005], f[100005][20];

void dfs(int u, int fa) {
	for (int v : g[u]) {
		if (v == fa) continue;
		f[v][0] = u;
		dep[v] = dep[u] + 1;
		dfs(v, u);
	}
}

int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	rrep(i, 19, 0) {
		if (dep[f[u][i]] >= dep[v]) {
			u = f[u][i];
		}
	}
	if (u == v) return u;
	rrep(i, 19, 0) {
		if (f[u][i] != f[v][i]) {
			u = f[u][i];
			v = f[v][i];
		}
	}
	return f[u][0];
}

void solve() {
	dfs(1, 0);
	rep(i, 1, 19) rep(j, 1, n) {
		f[j][i] = f[f[j][i-1]][i-1];
	}
	int q;
	cin >> q;
	rep(_, 1, q) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox && oy) {
			int ans = dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1;
			cout << ans << endl;
		 } else if (ox || oy) {
		 	cout << 1 << endl;
		 } else {
		 	cout << (s == t) << endl;
		 }
	}
} 
}

namespace sol3 {
int rt;
vector<int> gall(int s, int t, int f) {
	if (!f) return {s};
	if (s == t) return {s};
	if (s == rt || t == rt) return {s, t};
	return {s, t, rt};
}
	
void solve() {
	rep(i, 1, n) if (g[i].size() == n-1) rt = i;
	int q;
	cin >> q;
	rep(_, 1, q) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		int ans = 0;
		for (int x : gall(s, t, ox)) for (int y : gall(t, s, oy)) {
			int rnk;
			if (x == y) {
				rnk = 1;
			} else if (x == rt) {
				rnk = 2;
			} else {
				if (y == rt) rnk = 2;
				else rnk = 3;
			}
			if (rnk <= r) ans++;
		}
		cout << ans << endl;
	}
}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c;
	cin >> c;
	cin >> n;
	rep(i, 1, n-1) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u); 
	}
	if (c == 1) sol3::solve();
	if (c == 2) sol2::solve();
	if (5 <= c && c <= 8) sol1::solve();
}
