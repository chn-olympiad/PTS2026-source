#include<bits/stdc++.h>
#define endl '\n'
#define MSOD

using namespace std;
using ll = long long;

constexpr ll N = 5e3 + 5, M = 998244353;

int n;
ll f[N]/*到父亲是一条重链的概率*/, g[N]/*重链长度的期望*/, ans[N][N]/*i 有 j 条轻边的概率*/;
vector<int> T[N];
inline ll quick_pow(ll a, ll b) {
	ll res = 1;
	while(b) {
		if(b & 1) {
			res *= a, res %= M;
		}
		a *= a, a %= M, b >>= 1;
	}
	return res;
}
inline ll inv(ll x) {
	return quick_pow(x, M - 2);
}
inline void dfs(int u, int fa) {
	if((int)T[u].size() == 1 && T[u][0] == fa) {g[u] = 1;return;}
	ll sm = 0;
	for(auto v : T[u]) {
		if(v != fa) {
			dfs(v, u);
			sm += g[v], sm %= M;
		}
	}
	for(auto v : T[u]) {
		if(v != fa) {
			f[v] = g[v] * inv(sm) % M;
			g[u] += f[v] * g[v] % M, g[u] %= M;
		}
	}
	g[u] ++;
	g[u] %= M;
	return;
}
ll tmp[N];
inline void dfs1(int u, int fa) {
	if(u != 1) {
		for(int i = 0 ; i <= n ; i ++) {
			tmp[i] = ans[u][i];
		}
		for(int i = n ; i >= 1 ; i --) {
			tmp[i] = tmp[i - 1] * (M - f[u] + 1) % M;
		}
		tmp[0] = 0;
		for(int i = 0 ; i <= n ; i ++) {
			ans[u][i] = ans[u][i] * f[u] % M;
			ans[u][i] += tmp[i], ans[u][i] %= M;
		}
	}
	for(auto v : T[u]) {
		if(v != fa) {
			for(int i = 0 ; i <= n ; i ++) {
				ans[v][i] = ans[u][i];
			}
			dfs1(v, u);
		}
	}
	return;
}
inline void solve() {
	cin>>n;
	for(int i = 1 ; i <= n ; i ++) {
		T[i].clear();
		f[i] = g[i] = 0;
		fill(ans[i], ans[i] + n + 1, 0ll);
	}
	for(int i = 1 ; i < n ; i ++) {
		int u, v;
		cin>>u>>v;
		T[u].push_back(v), T[v].push_back(u);
	}
	dfs(1, 0);
	ans[1][0] = 1;
	dfs1(1, 0);
	ll Ans = 0;
	for(int i = 1 ; i <= n ; i ++) {
		ll E = 0;
		for(int j = 0 ; j <= n ; j ++) {
			E += ans[i][j] * j % M, E %= M;
		}
		Ans += E, Ans %= M;
	}
	cout<<Ans<<endl;
	return;
}
/*
0 2

5
1 2
1 3
2 4
2 5

8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
signed main() {
	ios::sync_with_stdio(false), cout.tie(0), cin.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int TC = 1;
#ifdef MSOD
	cin>>TC>>TC;
#endif
	while(TC --) {solve();}
	return 0;
}
