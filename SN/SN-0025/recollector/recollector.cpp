#include <bits/stdc++.h>
//#define int long long
using namespace std;
using ll = long long;

const int N = 5005;
const ll mod = 998244353;
ll f[N][N], inv[N];
ll d[N], h[N][N];
int siz[N], dep[N];
vector<int> e[N];
int n;
ll ans;

void clear() {
	ans = 0;
	memset(f, 0, sizeof f);
	memset(dep, 0, sizeof dep);
	memset(siz, 0, sizeof siz);
	for (int i=1; i<=n; ++i) e[i].clear();
}

void dfs(int x, int fa) {
	siz[x] = 1; dep[x] = 1;
	int mxd = 0, sumd = 0;
	
	for (auto it=e[x].begin(); it!=e[x].end(); ++it) {
		if (*it == fa) { e[x].erase(it); break; }
	}
	
	if (e[x].empty()) {
		f[x][1] = 1;
		return;
	}
	
	for (int y : e[x]) {
		dfs(y, x);
		siz[x] += siz[y];
		mxd = max(mxd, dep[y]);
		sumd += dep[y];
	} dep[x] = 1 + mxd;
	
	
	fill(d, d+sumd+1, 0);
	d[0] = 1;
	
	int sz = e[x].size();
	fill(h[sz], h[sz]+sumd+1, 0);
	h[sz][0] = 1;
	
	for (int i=sz-1; i>=0; --i) {
		fill(h[i], h[i]+sumd+1, 0);
//		h[i][0] = 1;
		int y = e[x][i];
		for (int j=0; j<=sumd; ++j) {
//			h[i][j] = 0;
			for (int yd=1; yd<=dep[y]; ++yd) if (j - yd >= 0) 
				h[i][j] = (h[i][j] + h[i+1][j-yd] * f[y][yd] % mod) % mod;
		}
	}
	
	int nsd = 0;
	for (int i=0; i<sz; ++i) {
		int y = e[x][i];
		for (int l=1; l<=dep[y]; ++l) if (f[y][l]) {
			for (int ls=0; ls<=nsd; ++ls) if (d[ls]) {
				for (int rs=0; rs<=sumd-nsd-dep[y]; ++rs) if (h[i+1][rs]) {
					int nowsiz = ls + rs + l;
					ll P = d[ls] * h[i+1][rs] % mod * f[y][l] % mod * inv[nowsiz] % mod * l % mod;
					f[x][l+1] = (f[x][l+1] + P) % mod;
					ans = (ans + (siz[x] - 1 - siz[y]) * P % mod) % mod;
				}
			}
		}
		nsd += dep[y];
		for (int j=sumd; j>=0; --j) {
			d[j] = 0;
			for (int yd=1; yd<=dep[y]; ++yd) if (j - yd >= 0) 
				d[j] = (d[j] + d[j-yd] * f[y][yd] % mod) % mod;
		}
	}
}

void solve() {
	cin >> n;
	for (int i=1; i<n; ++i) {
		int x, y;
		cin >> x >> y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1, 0);
//	for (int i=1; i<=n; ++i) {
//		for (int j=1; j<=3; ++j) {
//			cerr << i << ' ' << j << ' ' << f[i][j] << '\n';
//		}
//	}
	cout << ans << '\n';
	clear();
}

ll qpow(ll a, int b) {
	ll r = 1;
	for (; b; b>>=1) {
		if (b & 1) r = r * a % mod;
		a = a * a % mod;
	} return r;
}

void init() {
	inv[0] = 0;
	for (int i=1; i<N; ++i) inv[i] = qpow(i, mod-2);
}
 
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	init();
	int c, T;
	cin >> c >> T;
	while (T--) {
		solve();
	}

	return 0;
}

