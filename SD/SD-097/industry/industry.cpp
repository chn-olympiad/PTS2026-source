#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef unsigned long long ull;
const int N = 1e5 + 5, mod = 998244353;
int n, h[N], e[N * 2], ne[N * 2], idx;
void add(int a, int b) {
	e[idx] = b, ne[idx] = h[a], h[a] = idx++;
}
namespace Sub1 {
	int du[N];
	int calc(int x, int y, int rt) {
		if (x == rt) {
			if (y == rt) return 1;
			else return 2;
		} else {
			if (y == x) return 1;
			else if (y == rt) return 2;
			else return 3;
		}
	}
	void work() {
		For(i, 1, n - 1) {
			int a, b;
			cin >> a >> b;
			du[a]++, du[b]++;
		}
		int rt = 0;
		For(i, 1, n) if (du[i] == n - 1) rt = i;
		//cout << rt << '\n';
		int m;
		cin >> m;
		For(i, 1, m) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			set<int> S;
			S.insert(s), S.insert(t);
			if (s != t) S.insert(rt);
			set<int> T = S;
			if (ox == 0) S.clear(), S.insert(s);
			if (oy == 0) T.clear(), T.insert(t);
			int ans = 0;
			for (auto i : S) {
				for (auto j : T) {
					if (calc(i, j, rt) <= r) {
						ans++;
					}
				}
			}
			cout << ans << '\n';
		}
	}
}
namespace Sub2 {
	int f[N][21], dep[N];
	void dfs(int x, int father) {
		f[x][0] = father, dep[x] = dep[father] + 1;
		for (int i = h[x]; ~i; i = ne[i]) {
			int j = e[i];
			if (j == father) continue;
			dfs(j, x);
		}
	}
	int lca(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		Dec(i, 20, 0) {
			if (dep[f[x][i]] >= dep[y]) x = f[x][i];
		}
		if (x == y) return x;
		Dec(i, 20, 0) {
			if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
		}
		return f[x][0];
	}
	void work() {
		memset(h, -1, sizeof(h));
		For(i, 1, n - 1) {
			int a, b;
			cin >> a >> b;
			add(a, b), add(b, a);
		}
		dfs(1, 0);
		For(i, 1, 20) For(j, 1, n) f[j][i] = f[f[j][i - 1]][i - 1];
		int m;
		cin >> m;
		For(i, 1, m) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (s == t) cout << 1 << '\n';
			else {
				if (ox == 0) cout << (oy == 1) << '\n';
				else if (oy == 0) cout << (ox == 1) << '\n';
				else {
					int sfa = lca(s, t);
					int dist = dep[s] + dep[t] - 2 * dep[sfa] + 1;
					cout << dist << '\n';
				}
			}
		}
	}
}
int c;
namespace Sub3 {
	int point[N];
	vector<int> son[N];
	ull hsh[N];
	int sz[N];
	mt19937 Franklin(20100807);
	ull H[N];
	ull quickpow(ull a, int b, int mod) {
		ull res = 1;
		while (b) {
			if (b & 1) res = res * a % mod;
			a = a * a % mod;
			b >>= 1;
		}
		return res;
	}
	int check(int x, int y) {
		//cout << x << ' ' << y << ' ' << hsh[x] << ' ' << hsh[y] << '\n';
		int p = son[x].size(), q = son[y].size();
		if (hsh[x] == hsh[y]) return 1;
		if (!p) return 0;
		if (!q) return 2;
		For(i, 0, min(p, q) - 1) {
			if (hsh[son[x][i]] != hsh[son[y][i]]) {
				return check(son[x][i], son[y][i]);
			}
		}
		if (p > q) return 2;
		return 0;
	}
	bool cmp(int a, int b) {
		return check(a, b) == 2;
	}
	void dfs(int x, int fa) {
		sz[x] = 1, hsh[x] = 1;
		int scnt = 0;
		son[x].clear();
		for (int i = h[x]; ~i; i = ne[i]) {
			int j = e[i];
			if (j == fa) continue;
			dfs(j, x);
			son[x].push_back(j);
			scnt++;
		}
		for (int i = h[x]; ~i; i = ne[i]) {
			int j = e[i];
			if (j == fa) continue;
			sz[x] += sz[j];
			hsh[x] = (hsh[x] + hsh[j] * quickpow(H[sz[j]], scnt, mod) % mod) % mod;
		}
		sort(range(son[x]), cmp);
	}
	void dfs1(int x, int fa, int t, int &r) {
		if (check(x, t) != 2) return;
		r--;
		if (r <= 0) return;
		for (int i = h[x]; ~i; i = ne[i]) {
			int j = e[i];
			if (j == fa) continue;
			dfs1(j, x, t, r);
		}
	}
	int dep[N];
	void dfs2(int x, int fa) {
		dep[x] = dep[fa] + 1;
		for (int i = h[x]; ~i; i = ne[i]) {
			int j = e[i];
			if (j == fa) continue;
			dfs2(j, x);
		}
	}
	void work() {
		For(i, 1, n) H[i] = 1ull * Franklin() + 1;
		memset(h, -1, sizeof(h));
		For(i, 1, n - 1) {
			int a, b;
			cin >> a >> b;
			add(a, b), add(b, a);
		}
//		dfs(9, 0);
//		cout << check(9, 3) << '\n';
//		return;
		dfs2(1, 0);
		int m;
		cin >> m;
		For(i, 1, m) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (c == 3 || c == 4) {
				if (abs(dep[t] - dep[s]) <= 1) cout << 1 << '\n';
				else cout << 0 << '\n';
				continue;
			}
			dfs(s, 0);
			//For(j, 1, n) cout << hsh[j] << ' ';
			//cout << '\n'; 
//			For(j, 1, n) {
//				cout << j << ": ";
//				for (auto k : son[j]) cout << k << ' ';
//				cout << '\n';
//			}
			dfs1(s, 0, t, r);
			//cout << r << '\n';
			if (r >= 1) cout << 1 << '\n';
			else cout << 0 << '\n';
			//exit(0);
		}
	}
}
int main() {
	assert(freopen("industry.in", "r", stdin));
	assert(freopen("industry.out", "w", stdout));
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c;
	cin >> n;
	if (c <= 1) 
		Sub1::work();
	else if (c == 2) 
		Sub2::work();
	else 
		Sub3::work();
	return 0;
}
