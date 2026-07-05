#include <bits/stdc++.h>
using namespace std;
#define rep(i, x, y) for (int i = (x); i <= (y); i++)
#define per(i, x, y) for (int i = (x); i >= (y); i--)
int read() {
	char c = getchar(); int s = 0, f = 1;
	while (!isdigit(c)) { if (c == '-') f = -1; c = getchar(); }
	while (isdigit(c)) s = s * 10 + (c ^ 48), c = getchar();
	return s * f;
}
const int N = 1e5 + 5;
int H, n, qq, dep[N], mxdep[N], dp[N], a[N], fa[N], anc[N][19];
vector<int> e[N], Q[N];
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1, mxdep[u] = dep[u]; ::fa[u] = fa;
	for (auto v : e[u]) if (fa ^ v) {
		dfs(v, u);
		mxdep[u] = max(mxdep[u], mxdep[v]);
	} 
	dp[u] = mxdep[u] - dep[u];
	Q[dp[u]].push_back(u);
}
void dfs1(int u, int fa) {
	dep[u] = dep[fa] + 1;
	for (auto v : e[u]) if (v ^ fa) {
		dfs1(v, u); anc[v][0] = u;
	}
}
int LCA(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	per (i, 18, 0) if (dep[anc[u][i]] >= dep[v]) u = anc[u][i];
	if (u == v) return u;
	per (i, 18, 0) if (anc[u][i] ^ anc[v][i]) u = anc[u][i], v = anc[v][i];
	return anc[u][0];
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	H = read(), n = read();
	if (H == 1) {
		vector<int> buc(n + 1, 0);
		rep (i, 1, n - 1) {
			int u = read(), v = read();
			buc[u]++, buc[v]++;
		}
		int rt = 0;
		rep (i, 1, n) if (buc[i] > 1) rt = i;
//		cerr << rt << endl;
		qq = read();
		while (qq--) {
			int s = read(), t = read(), ox = read(), oy = read(), r = read();
			vector<int> chx = {s, t}, chy = {s, t}; 
			if (s == t) chx = chy = {s};
			if (s != rt && t != rt && s != t) chx.push_back(rt), chy.push_back(rt);
			if (ox == 0) chx = {s};
			if (oy == 0) chy = {t};
			int ans = 0;
			for (auto x : chx) for (auto y : chy) {
				if (x == y) ans++;
				else if (x == rt) ans += (r >= 2);
				else if (y == rt) ans += (r >= 2);
				else ans += (r >= 3);
			}
			cout << ans << '\n';
		}
		return 0;
	}
	rep (i, 1, n - 1) {
		int u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	}
	if (H >= 2 && H <= 4) {
		dfs1(1, 0);
		rep (j, 1, 18) rep (i, 1, n) anc[i][j] = anc[anc[i][j - 1]][j - 1];
		qq = read();
		while (qq--) {
			int s = read(), t = read(), ox = read(), oy = read(), r = read();
			int ans = 0;
			if (ox == 1 && oy == 1) {
				int lca = LCA(s, t);
				ans = dep[s] + dep[t] - 2 * dep[lca] + 1;
			} else if (ox == 1 || oy == 1) {
				ans = 1;
			} else if (s == t) {
				ans = 1;
			}
			cout << ans << '\n';
		}
		return 0;
	}
	if (H >= 5 && H <= 11) {
		qq = read();
		while (qq--) {
			int s = read(), t = read(), ox = read(), oy = read(), r = read();
			rep (i, 0, n) Q[i].clear();
			dfs(s, 0);
			for (auto to : Q[0]) a[to] = 1;
			int tot = 1;
			rep (i, 1, n) {
				vector<pair<vector<int>, int> > o;
				for (auto to : Q[i]) {
					vector<int> vec;
					for (auto v : e[to]) if (fa[to] ^ v) {
						vec.push_back(a[v]);
					}
					sort(vec.begin(), vec.end(), greater<int>{});
					o.push_back({vec, to});
				}
				sort(o.begin(), o.end());
				int lst = 0;
				rep (i, 1, (int)o.size() - 1) {
					if (o[i].first != o[i - 1].first) {
						tot++;
						rep (j, lst, i - 1) a[o[j].second] = tot;
						lst = i;
					}
				}
				tot++;
				rep (j, lst, (int)o.size() - 1) a[o[j].second] = tot;
			}
			int rk = 1;
			rep (i, 1, n) if (a[i] > a[t]) rk++;
			if (rk <= r) cout << "1\n";
			else cout << "0\n";
		}
		return 0;
	}
	return 0;
}
/*
54366 40832 0 1 3
*/