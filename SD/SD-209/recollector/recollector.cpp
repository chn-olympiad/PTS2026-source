#include <bits/stdc++.h>

using namespace std;

#define int long long 

const int N = 5e3 + 10, P = 998244353;

int n, inv[N], len[N], f, res, sz[N];
bool tag[N], flag;
vector<int> e[N];

int fpm(int a, int n)
{
	int res = 1;
	while (n) {
		if (n & 1) res = res * a % P;
		a = a * a % P;
		n /= 2;
	}
	return res;
}

void dfs(int u, int fa)
{
	if (flag) return;
	sz[u] = 1;
	if ((int)e[u].size() == 1 && fa) {
		len[u] = 1;
		return;
	}
	int son = 0, tot = 0;
	for (auto v : e[u]) {
		if (v == fa) continue;
		dfs(v, u); sz[u] += sz[v];
		if (tag[v]) {
			if (son) {
				flag = 1;
				return;
			} else son = v;	
		}
		tot += len[v];
	}
	if (!son) {
		flag = 1;
		return;
	}
	len[u] = len[son] + 1;
	f = f * len[son] % P * inv[tot] % P;
	for (auto v : e[u]) {
		if (v == fa || v == son) continue;
		res = (res + sz[v]) % P;
	}
}

void solve()
{
	cin >> n;
	for (int i = 1; i <= n; i++) {
		e[i].clear();
		inv[i] = fpm(i, P - 2);
	}
	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		e[u].push_back(v), e[v].push_back(u);
	}
	if (n > 20) {
		cout << "0\n";
		return;
	}
	int ans = 0;
	for (int S = 0; S < (1 << n); S++) {
		for (int i = 1; i <= n; i++) sz[i] = len[i] = 0;
		for (int i = 0; i < n; i++) {
			if (S >> i & 1) tag[i + 1] = 1;
			else tag[i + 1] = 0;
		}
		if (tag[1]) continue;
		flag = 0;
		f = 1, res = 0;
		dfs(1, 0);
		if (!flag) ans = (ans + f * res % P) % P;
	}
	cout << ans << "\n";
}

signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(0)->ios::sync_with_stdio(false);
	int c, _; cin >> c >> _;
	while (_--) solve();
	return 0;
}
//#include <bits/stdc++.h>
//
//using namespace std;
//
//#define int long long 
//
//const int N = 5e3 + 10, P = 998244353;
//
//int n, inv[N], g[N][N], g1[N][N], t[N], f[N][N], sz[N], cnt, q[N], ans;
//vector<int> e[N];
//
//int fpm(int a, int n)
//{
//	int res = 1;
//	while (n) {
//		if (n & 1) res = res * a % P;
//		a = a * a % P;
//		n /= 2;
//	}
//	return res;
//}
//
//void dfs(int u, int fa)
//{
//	sz[u] = 1;
//	f[u][0] = f[u][1] = 1;
//	vector<int> q; q.push_back(0);
//	for (auto v : e[u]) {
//		if (v == fa) continue;
//		q.push_back(v);
//		dfs(v, u); sz[u] += sz[v];
//	}
//	int cnt = (int)q.size() - 1;
//	for (int j = 1; j <= cnt + 1; j++) for (int i = 0; i <= n; i++) g[j][i] = 0; 
//	g[0][0] = 1;
//	for (int i = 1; i <= cnt; i++) {
//		for (int j = 0; j <= n; j++) {
//			for (int k = 0; k <= i; k++) {
//				g[i][j] = (g[i][j] + g[i - 1][j - k] * f[q[i]][k] % P) % P;
//			}
//		}
//	}
//	for (int j = 1; j <= cnt + 1; j++) for (int i = 0; i <= n; i++) g1[j][i] = 0; 
//	g1[cnt + 1][0] = 1;
//	for (int i = cnt; i >= 1; i--) {
//		for (int j = 0; j <= n; j++) {
//			for (int k = 0; k <= i; k++) {
//				g1[i][j] = (g1[i][j] + g1[i + 1][j - k] * f[q[i]][k] % P) % P;
//			}
//		}
//	}
//	for (int i = 1; i <= cnt; i++) {
//		for (int j = 1; j <= n; j++) t[j] = 0;
//		for (int len = 1; len <= n; len++) {
//			for (int i = 0; i <= len; i++) {
//				t[len] += g[i - 1][i] * g1[i + 1][len - i] % P;
//				if (t[len] >= P) t[len] -= P;
//			}
//		}
//		int ff = 0;
//		for (int len = 1; len <= n; len++) {
//			for (int j = 1; j <= len; j++) {
//				f[u][j] += f[q[i]][j - 1] * (j - 1) % P * inv[len] % P * t[len - j + 1] % P;
//				ff = ff + f[q[i]][j - 1] * (j - 1) % P * inv[len] % P * t[len - j + 1] % P;
//				if (ff >= P) ff -= P;
//				if (f[u][j] >= P) f[u][j] -= P;
//			}
//		}
//		ans = (ans + (1 - ff + P) % P * sz[q[i]] % P) % P;
//	}
//}
//
//void solve()
//{
//	cin >> n;
//	for (int i = 1; i <= n; i++) {
//		e[i].clear();
//		inv[i] = fpm(i, P - 2);
//	}
//	for (int i = 1; i < n; i++) {
//		int u, v; cin >> u >> v;
//		e[u].push_back(v), e[v].push_back(u);
//	}
//	dfs(1, 0);
//	cout << ans << "\n";
//}
//
//signed main()
//{
////	freopen("recollector3.in", "r", stdin);
////	freopen("1.txt", "w", stdout);
//	cin.tie(0)->ios::sync_with_stdio(false);
//	int c, _; cin >> c >> _;
//	while (_--) solve();
//	return 0;
//}
