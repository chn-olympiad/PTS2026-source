#include <bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)

using namespace std;

const int mod = 998244353;

int tid, T, n, sz[5010], t[5010], id[5010];
int fac[5010], inv[5010], f[5010][5010], g[5010], h[5010];
vector<int> e[5010], tree[20010];
stack< vector<int> > res;

inline int qp(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = 1LL * a * res % mod;
		b >>= 1;
		a = 1LL * a * a % mod;
	}
	return res;
}

void init() {
	fac[0] = 1;
	rep (i,1,5000) fac[i] = 1LL * fac[i - 1] * i % mod;
	inv[5000] = qp(fac[5000], mod - 2);
	per (i,5000,1) inv[i - 1] = 1LL * i * inv[i] % mod;
	rep (i,1,5000) inv[i] = 1LL * inv[i] * fac[i - 1] % mod;
	res.push(vector<int>(1, 1));
}

vector<int> mul(const vector<int>& a, const vector<int>& b) {
	int n = a.size(), m = b.size();
	vector<int> res(n + m - 1, 0);
	rep (i,0,n - 1) rep (j,0,m - 1) res[i + j] = (res[i + j] + 1LL * a[i] * b[j] % mod) % mod;
	return res;
}

void create(int u, int l, int r) {
	if (l == r) {
		vector<int>(sz[id[l]] + 1, 0).swap(tree[u]);
		rep (i,0,sz[id[l]]) tree[u][i] = f[id[l]][i];
		return;
	}
	create(u << 1, l, (l + r) / 2);
	create(u << 1 | 1, (l + r) / 2 + 1, r);
	tree[u] = mul(tree[u << 1], tree[u << 1 | 1]);
}

void calc(int u, int l, int r, int p) {
	if (l == r) {
		int n = res.top().size();
//		cerr << p << ' ' << l << ' ' << n << ' ' << id[l] << endl;
		rep (i,0,n - 1) rep (j,1,sz[id[l]]) {
			int temp = 1LL * f[id[l]][j] * res.top()[i] % mod * j % mod * inv[i + j] % mod;
//			cerr << i << ' ' << j << ' ' << f[id[l]][j] << ' ' << res.top()[i] << "ATZ.\n";
			h[id[l]] = (h[id[l]] + temp) % mod;
			f[p][j + 1] = (f[p][j + 1] + temp) % mod;
		}
		return;
	}
	res.push(mul(res.top(), tree[u << 1 | 1]));
	calc(u << 1, l, (l + r) / 2, p);
	res.pop();
	res.push(mul(res.top(), tree[u << 1]));
	calc(u << 1 | 1, (l + r) / 2 + 1, r, p);
	res.pop();
}

void DFS1(int u, int p) {
	sz[u] = 1;
	if (e[u].size() == 1u && p) {
		f[u][1] = 1;
		return;
	}
	int n = 0;
	for (int v : e[u]) if (v != p) DFS1(v, u);
	for (int v : e[u]) if (v != p) id[++ n] = v;
	create(1, 1, n);
	calc(1, 1, n, u);
	sz[u] = 1;
	for (int v : e[u]) if (v != p) sz[u] += sz[v];
}

void DFS2(int u, int p) {
//	cerr << u << ' ' << h[u] << ' ';
	h[u] = (h[p] + 1 - h[u] + mod) % mod;
//	cerr << h[u] << endl;
	for (int v : e[u]) if (v != p) DFS2(v, u);
}

void solve() {
	cin >> n;
	rep (i,0,n) vector<int>().swap(e[i]), g[i] = sz[i] = h[i] = t[i] = 0;
	rep (i,0,n) rep (j,0,n) f[i][j] = 0;
	rep (i,2,n) {
		int u, v;
		cin >> u >> v;
		e[u].emplace_back(v), e[v].emplace_back(u);
	}
	DFS1(1, 0);
//	rep (i,1,n) rep (j,1,n) cerr << f[i][j] << " \n"[j == n];
	h[1] = 1;
	DFS2(1, 0);
	int ans = 0;
	rep (i,1,n) ans = (ans + h[i]) % mod;
	cout << ans << '\n';
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cerr << "???\n";
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> tid >> T;
	init();
	while (T --) solve();
	return 0;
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