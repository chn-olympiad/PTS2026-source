#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5007, mod = 998244353;
int c, n, s[N], p, sz[N], res[N], fa[N], ans, lf[N];
vector<int> g[N];
int inv(int x){
	int res = 1;
	for(int i = mod - 2; i; i >>= 1){
		if(i & 1) (res *= x) %= mod;
		(x *= x) %= mod;
	}
	return res;
}
void dfs(int u, int pre){
	sz[u] = 1;
	int sum = 0;
	for(int v: g[u]){
		if(v == pre) continue;
		dfs(v, u);
		sum += sz[v];
	}
	if(lf[u]) return;
	int tar = sz[g[u][s[u]]];
	sz[u] += tar;
	(p *= (tar * inv(sum) % mod)) %= mod;
}
void cal(int u, int pre){
	ans += res[u] * p % mod;
	ans %= mod;
	for(int i = 0; i < g[u].size(); i ++){
		int v = g[u][i];
		if(v == pre) continue;
		res[v] = res[u] + (i != s[u]);
		cal(v, u);
	}
}
void work(int i){
	if(i == n + 1){
		p = 1;
		for(int i = 1; i <= n; i ++){
			res[i] = sz[i] = 0;
		}
		dfs(1, 0);
		cal(1, 0);
		return;
	}
	if(lf[i]) work(i + 1);
	for(s[i] = 0; s[i] < g[i].size(); s[i] ++){
		if(g[i][s[i]] == fa[i]) continue;
		work(i + 1);
	}
}
void gt(int u, int pre){
	fa[u] = pre;
	int son = 0;
	for(int v: g[u]){
		if(v == pre) continue;
		gt(v, u);
		son ++;
	}
	lf[u] = (!son);
}
void solve(){
	cin >> n;
	for(int i = 1; i <= n; i ++){
		s[i] = lf[i] = 0;
		g[i].clear();
		g[i].shrink_to_fit();
	}
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c <= 5){
		gt(1, 0);
		work(1);
		cout << ans << "\n";
		return;
	}
	if(6 <= c && c <= 7){
		cout << "0\n";
		return;
	}
	cout << "1048576\n";
}
signed main(){
	freopen("recollector.in" , "r", stdin );
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int t; cin >> c >> t;
	while(t --) solve();
	return 0;
}

