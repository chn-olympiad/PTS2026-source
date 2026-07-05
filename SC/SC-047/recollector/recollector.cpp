#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll maxn = 5010, mod = 998244353;
struct node {
	ll u, v;
	ll next_;
};
node a[maxn * 5];
ll head[maxn], index_ = 0;
ll f[maxn][maxn], g[maxn][maxn], ans, g1[maxn][maxn];
ll inv[maxn], c, siz[maxn];
ll mxSonsiz[maxn];
ll bpre[maxn][maxn];
ll n;
ll quickpower(ll x, ll power) {
	ll s = 1;
	while (power) {
		if (power & 1)s = s * x % mod;
		x = x * x % mod;
		power /= 2;
	}
	return s;
}
void init() {
	for (ll i = 0; i <= n; i++)head[i] = -1;
	for (ll i = 1; i <= n; i++)inv[i] = quickpower(i, mod - 2);
	index_ = 0;
}
void add(ll u, ll v) {
	a[index_].u = u, a[index_].v = v;
	a[index_].next_ = head[u], head[u] = index_;
	index_++;
}
void ClEaR() {
	for (ll i = 0; i <= n; i++) {
		for (ll j = 0; j <= n; j++) {
			f[i][j] = 0, g[i][j] = 0, g1[i][j] = 0, bpre[i][j] = 0;
		}
		siz[i] = 0, mxSonsiz[i] = 0;
	}
	ans = 0;
}
void dfs(ll x, ll from) {
	siz[x] = 1, g[x][0] = 1;
	bool is_lv = true;
	for (ll i = head[x]; i != -1; i = a[i].next_) {
		if (a[i].v == from)continue;
		is_lv = false;
		dfs(a[i].v, x);
	}
	if (is_lv) {
		f[x][1] = 1;
		return;
	}
	for (ll i = head[x]; i != -1; i = a[i].next_) {
		if (a[i].v == from)continue;
		for (ll j = siz[x]; j >= 0; j--) { // 算到现在总和多少
			for (ll k = siz[a[i].v]; k >= 0; k--) { //下一步融进来多少
				g1[x][k + j] = (g1[x][k + j] + g[x][j] * f[a[i].v][k] % mod) % mod;
			}
		}
		for (ll j = siz[x] + siz[a[i].v]; j >= 0; j--) {
			g[x][j] = g1[x][j], g1[x][j] = 0;
		}
		mxSonsiz[x] = max(mxSonsiz[x], siz[a[i].v]);
		siz[x] += siz[a[i].v];
	}
	for (ll i = 1; i <= siz[x]; i++) {
		bpre[x][i] = (g[x][i] * inv[i] % mod + bpre[x][i - 1]) % mod;
	}
	for (ll j = 1; j <= ((c == 11 || c == 12) ? min(100ll, mxSonsiz[x] + 1) : mxSonsiz[x] + 1); j++) { //长度为多少
		for (ll i = head[x]; i != -1; i = a[i].next_) {//v
			if (a[i].v == from)continue;
			if (f[a[i].v][j - 1] == 0)continue;
			f[x][j] = (f[x][j] + f[a[i].v][j - 1] * (bpre[x][siz[x]] - bpre[x][j - 1]+mod) % mod * (j - 1) % mod ) % mod;
			ans = (ans + f[a[i].v][j - 1] * (bpre[x][siz[x]] - bpre[x][j - 1]+mod) % mod * (j - 1) % mod * (siz[x] - siz[a[i].v] - 1) % mod) % mod;
		}
	}
}
void solve() {
	cin >> n;

	ClEaR();
	init();
	for (ll i = 1; i < n; i++) {
		ll u, v;
		cin >> u >> v;
		add(u, v), add(v, u);
	}
	dfs(1, 0);
//	for (ll i = 1; i <= n; i++) {
//		for (ll j = 0; j <= n; j++) {
//			cout << "g[" << i << "][" << j << "]:" << g[i][j] << " ";
//		}
//		cout << '\n';
//	}
}
signed main() {
//	freopen("recollector3.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	ll tim;
	cin >> c >> tim;
	while (tim--) {
		solve();
		cout << ans << '\n';
	}

}
/*
0 1
5
1 2
1 3
2 4
2 5
0 1

8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

349069493
*/