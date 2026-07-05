#include <bits/stdc++.h>
using namespace std;

namespace gxk {
	void main();
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	gxk::main();
	return 0;
}

// ---

#define int long long
namespace gxk {
	const int maxn = 5010, mod = 998244353;
	
	int c, T, n, inv[maxn], p[maxn];
	vector <int> G[maxn];
	
	struct beibao {
		vector <int> v;
		int& operator [] (int x) {
			return v[x];
		}
		void print() {
			for (int i = 0; i < v.size(); i++) {
				cout << v[i] << ' ';
			}
			cout << '\n';
			return ;
		}
	} f[maxn], g[maxn], b[maxn], now;
	
	beibao times(beibao a, beibao b) {
			int n = a.v.size(), m = b.v.size();
			int sz = n + m - 1;
			beibao c;
			for (int i = 0; i < sz; i++) {
				c.v.push_back(0);
			}
			for (int i = 0; i < n; i++) {
				for (int j = 0; j < m; j++) {
					c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
				}
			}
			return c;
	}
	
	void queyi(int l, int r, beibao now) {
//		cout << l << ' ' << r << ' ';
//		now.print();
		if (l == r) {
			g[l] = now;
			return ;
		}
		int mid = ((l + r) >> 1);
		beibao noww = now;
		for (int i = l; i <= mid; i++) {
			noww = times(noww, b[i]);
		}
		queyi(mid + 1, r, noww);
		noww = now;
		for (int i = mid + 1; i <= r; i++) {
			noww = times(noww, b[i]);
		}
		queyi(l, mid, noww);
		return ;
	}
	
	int idx[maxn], sz[maxn], ddp[maxn];
	
	void dfs(int u, int fa) {
		sz[u] = 1;
		ddp[u] = 1;
		if (G[u].size() == 1 && u != 1) {
			f[u].v.clear();
			f[u].v.push_back(0);
			f[u].v.push_back(1);
			return ;
		}
		int cnt = 0;
		for (int i = 0; i < G[u].size(); i++) {
			int to = G[u][i];
			if (to == fa) continue;
			dfs(to, u);
			ddp[u] = max(ddp[u], ddp[to] + 1);
		}
		for (int i = 0; i < G[u].size(); i++) {
			int to = G[u][i];
			if (to == fa) continue;
			idx[++cnt] = to;
			b[cnt] = f[to];
			sz[u] += sz[to];
		}
		now.v.clear();
		now.v.push_back(1);
		f[u].v.clear();
		for (int i = 0; i <= ddp[u]; i++) {
			f[u].v.push_back(0);
		}
//		for (int i = 1; i <= cnt; i++) b[i].print();
		queyi(1, cnt, now);
		for (int i = 1; i <= cnt; i++) {
			int to = idx[i];
//			if (u == 1) {
//				cout << to << ":\n";
//				for (int k = 0; k < g[i].v.size(); k++) {
//					cout << g[i][k] << ' ';
//				}
//				cout << '\n';
//			}
			for (int j = 1; j <= f[to].v.size(); j++) {
				for (int k = 0; k < g[i].v.size(); k++) {
					int Ame = f[to][j - 1] * g[i][k] % mod * (j - 1) % mod * inv[j + k - 1] % mod;
//					if (u == 2) cout << u << ' ' << to << ' ' << j << ' ' << k << ' ' << Ame << endl;
					f[u][j] = (f[u][j] + Ame) % mod;
					p[to] = (p[to] + Ame) % mod;
				}
			}
		}
//		cout << u << ":\n";
//		for (int i = 0; i <= sz[u]; i++) {
//			cout << f[u][i] << ' ';
//		}
//		cout << '\n';
		return ;
	}
	
	void main() {
		inv[1] = 1;
		for (int i = 2; i <= maxn - 10; i++) {
			inv[i] = inv[mod % i] * (mod - mod / i) % mod;
		}
		cin >> c >> T;
		while (T--) {
			cin >> n;
			for (int i = 1; i <= n; i++) {
				p[i] = 0;
				G[i].clear();
			}
			for (int i = 1; i < n; i++) {
				int u, v;
				cin >> u >> v;
				G[u].push_back(v);
				G[v].push_back(u);
			}
			dfs(1, 0);
			int ans = 0;
			for (int i = 2; i <= n; i++) {
//				for (int j = 0; j < f[i].v.size(); j++) {
//					cout << f[i][j] << ' ';
//				}
//				cout << '\n';
				ans = (ans + (1 - p[i]) * sz[i]) % mod;
			}
			cout << ((ans % mod + mod) % mod) << '\n';
		}
		
		return ;
	}
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
