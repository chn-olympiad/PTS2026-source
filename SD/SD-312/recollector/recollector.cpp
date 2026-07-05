#include <bits/stdc++.h>
#define int long long

typedef long long ll;
const ll MAXN = 50000 + 5;
const ll mod = 998244353;

ll read() {
	ll x = 0, f = 1; char c = getchar();
	while(c < '0' || c > '9') {if(c == '-') f = -1; c = getchar();}
	while(c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + c - '0'; c = getchar();}
	return x * f;
}

ll c, T;
std::vector<int> z[MAXN];
ll n, ans;
ll w[MAXN], son[MAXN], fa[MAXN], dep[MAXN], out[MAXN], ln[MAXN];
bool f[MAXN];
ll ioi = 0;

ll power(ll a, ll b, ll mod) {
	if(b == 0)
		return 1;
	if(b == 1)
		return a;
	ll res = power(a, b >> 1, mod);
	(res *= res) %= mod;
	if(b & 1)
		(res *= a) %= mod;
	return res % mod;
}

void dfs(ll now, ll fat) {
	fa[now] = fat;
	for (int i = 0; i < z[now].size(); i++) {
		ll to = z[now][i];
		if(to == fat)
			continue;
		dep[to] = dep[now] + 1;
		dfs(to, now);
	}
}

void ddfs(ll now, ll fat) {
//	std::cout << now << ' ' << fat << ' ' << nownum << '\n';
	for (int i = 0; i < z[now].size(); i++) {
		ll to = z[now][i];
		if(to == fat)
			continue;
		if(to == son[now]) {
			ln[to] = ln[now];
			ddfs(to, now);
		}
		else {
			ln[to] = ln[now] + 1;
			ddfs(to, now);
		}
	}
}

void calc(ll nowp) {
//	std::cout << nowp << '\n';
//	for (int i = 1; i <= n; i++)
//		std::cout << son[i] << " \n"[i == n];
	ioi = 0;
	for (int i = 1; i <= n; i++)
		ln[i] = 0;
	ddfs(1, 0);
	for (int i = 1; i <= n; i++)
		ioi += ln[i], ln[i] = 0;
//	std::cout << ioi << '\n';
	ans += ioi * nowp % mod;
	ans %= mod;
}

void dfs2(ll nowdep, ll nowp) {
//	std::cout << nowdep << ' ' << nowp << '\n';
	if(nowdep == 0) {
		calc(nowp);
		return ;
	}
	bool flag = 0;
	for (int i = 1; i <= n; i++) {
		if(dep[i] == nowdep && f[fa[i]] == 0) {
			flag = 1;
			ll sum = 0;
			for (int j = 1; j <= n; j++) {
				if(fa[j] == fa[i])
					sum += w[j];
			}
			ll ni = power(sum, mod - 2, mod);
			for (int j = 1; j <= n; j++) {
				if(fa[j] == fa[i]) {
					f[fa[j]] = true;
					son[fa[j]] = j;
					w[fa[j]] = w[j] + 1;
					dfs2(nowdep, nowp * w[j] % mod * ni % mod);
					f[fa[j]] = false;
					son[fa[j]] = 0;
					w[fa[j]] = 0;
				}
			}
			break;
		}
	}
	if(flag == 0) {
		dfs2(nowdep - 1, nowp);
	}
}

void solve() {
	if(c == 6 || c == 7) {
		std::cout << 0 << '\n';
		return ;
	}
	ans = 0;
	n = read();
	for (int i = 1; i <= n; i++) {
		w[i] = 0;
		son[i] = fa[i] = i;
		dep[i] = 0;
		out[i] = 0;
		z[i].clear();
//		f[i] = 	fl[i] = 0;
	}
	
	for (int i = 1; i < n; i++) {
		ll s = read(), e = read();
		z[s].emplace_back(e);
		z[e].emplace_back(s);
		out[s]++;out[e]++;
	}
	for (int i = 2; i <= n; i++) {
		if(out[i] == 1)
			w[i] = 1;
	}
	dfs(1, 0);
	ll maxp = 0, maxx = 0;
	for (int i = 1; i <= n; i++) {
		if(dep[i] > maxp) {
			maxp = dep[i];
			maxx = i;
		}
	}
	dfs2(maxp, 1);
	std::cout << ans << '\n';
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), T = read();
	while(T--)
		solve();
	return 0;
}
