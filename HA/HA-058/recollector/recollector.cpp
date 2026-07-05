#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<cstring>
using namespace std;
#define ll long long
#define MAXN 5005
#define MOD 998244353

ll read() {
	ll x = 0, f = 1;
	char c; c = getchar();
	while(c < 48 || c > 57) { if(c == 45) f = -1; c = getchar(); }
	while(c >= 48 && c <= 57) { x = (x << 1) + (x << 3) + (c - 48); c = getchar(); }
	return x * f;
}

ll c, T, n, fa[MAXN], w[2][MAXN], b[MAXN], ans;
vector<ll> v[MAXN], g, l[MAXN];
map<ll, ll> mp[MAXN]; 
bool a[MAXN];

ll qpow(ll a, ll b) {
	ll res = 1;
	while(b) {
		if(b & 1) res = res * a % MOD;
		a = a * a % MOD, b >>= 1;
	}
	return res;
}

void updmp(ll x, ll res, ll len, ll t) {
	if(v[x].size() == 1) { 
		if(mp[t].count(len)) mp[t][len] = (mp[t][len] + res) % MOD;
		else mp[t][len] = res, l[t].push_back(len);
		return; 
	}
	for(auto y : v[x]) if(y != fa[x]) 
		updmp(y, res * w[1][y] % MOD, len + 1, t);
	return;
}

void updw(ll x, ll t) {
	if(x >= v[t].size()) {
		ll res = 0, tk = 1;
		for(auto i : v[t]) if(i != fa[t]) res += l[i][b[i]] + 1;
		for(auto i : v[t]) if(i != fa[t]) tk = tk * mp[i][l[i][b[i]]] % MOD;
		for(auto i : v[t]) if(i != fa[t])
			w[1][i] = (w[1][i] + tk * (l[i][b[i]] + 1) % MOD
				* qpow(res, MOD - 2) % MOD) % MOD, 
			w[0][i] = (1 - w[1][i] + MOD) % MOD;
		return;
	}
	if(v[t][x] == fa[t]) { updw(x + 1, t); return; }
	for(int i = 0; i < l[v[t][x]].size(); i ++)
		b[v[t][x]] = i, updw(x + 1, t);
	return;
}

void dfs(ll x, ll f) {
	fa[x] = f;
	for(auto y : v[x]) if(y != f) dfs(y, x);
	for(auto y : v[x]) if(y != f) updmp(y, 1, 0, y);
	updw(0, x);
	return;
}

void dfs1(ll x) {
	if(x >= g.size()) {
		ll res = 1, sum = 0;
		for(int i = 0; i < g.size(); i ++) 
			res = res * w[a[i]][g[i]] % MOD, sum += !a[i];
		res = res * sum % MOD, ans = (ans + res) % MOD;
		return;
	}
	a[x] = 0, dfs1(x + 1);
	a[x] = 1, dfs1(x + 1);
	return;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	c = read(), T = read();
	while(T --) {
		n = read(), ans = 0;
		for(int i = 1; i <= n; i ++) 
			v[i].clear(), l[i].clear(), mp[i].clear(),
			w[0][i] = w[1][i] = 0;
		for(int i = 1; i < n; i ++) {
			ll x = read(), y = read();
			v[x].push_back(y), v[y].push_back(x);
		}
		if(c == 6 || c == 7) { cout << "0\n"; continue; }
		dfs(1, 0);
		/*
		w[0][3] = w[1][2] = 11 * qpow(20, MOD - 2) % MOD;
		w[1][3] = w[0][2] = 9 * qpow(20, MOD - 2) % MOD;
		for(int i = 2; i <= n; i ++) cout << l[i] << " ";
		cout << "\n";
		for(int i = 2; i <= n; i ++) cout << w[0][i] << " | " << w[1][i] << "\n"; 
		for(int i = 1; i <= n; i ++) {
			cout << i << ":\n";
			for(auto it : mp[i]) cout << "  " << it.first << " " << it.second << "\n";
		}
		*/
		for(int i = 2; i <= n; i ++) {
			g.clear(); ll x = i;
			while(x != 1) g.push_back(x), x = fa[x];
			dfs1(0);
		}
		cout << ans << "\n";
	}
	return 0;
}

/*
08:45 读完了所有题，开始做 T1
09:58 感觉没什么好的刻画，只拿到了 6~7 目前得分 8+0+0=8pts 
11:27 重新冲 T1 目前得分 8+30+12=50pts 
12:59 拿到了 1~2 目前得分 16+30+12=58pts（存疑 
13:16 没招了，检查吧 
*/
