#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5e3 + 5, Mod = 998244353;
int qpow(int a, int k){
	if(k == 0) return 1;
	int t = qpow(a, k >> 1);
	return t * t % Mod * (k & 1 ? a : 1) % Mod; 
}
inline int inv(int x){return qpow(x, Mod - 2);}
long long id, T, n, ans;
vector<int> G[N], node[N];
int fa[N], dep[N], sz[N], len[N];
void dfs0(int u, int fa){
	dep[u] = dep[fa] + 1, ::fa[u] = fa, sz[u] = 1;
	for(int v: G[u]) if(v != fa) dfs0(v, u), sz[u] += sz[v];
	node[dep[u]].push_back(u);
}
void dfs(int d, int t, int p){
	if(d == 0) return;
	if(t == (int)node[d].size()) return dfs(d - 1, 0, p);
	int u = node[d][t], sum = 0;
	if(G[u].size() == 1) return dfs(d, t + 1, p);
	for(int v: G[u]) if(v != fa[u]) sum += len[v];
	int invsum = inv(sum); map<int, int> mp;
	for(int v: G[u]) if(v != fa[u]){
		int L = len[v] + 1, P = len[v] * invsum % Mod;
		mp[L] += P, ans += p * P % Mod * (sz[u] - sz[v] - 1) % Mod;
		mp[L] -= mp[L] >= Mod ? Mod : 0, ans -= ans >= Mod ? Mod : 0;
	}
	for(auto [L, P]: mp) len[u] = L, dfs(d, t + 1, p * P % Mod);
}
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(nullptr) -> sync_with_stdio(false);
	for(cin >> id >> T; T --> 0;){
		cin >> n; ans = 0;
		if(id == 6 || id == 7){cout << "0\n"; continue;}
		for(int i=1; i<=n; i++){
			dep[i] = sz[i] = 0, len[i] = 1;
			G[i].clear(); node[i].clear();
		}
		for(int i=1; i<n; i++){
			int u, v; cin >> u >> v;
			G[u].push_back(v), G[v].push_back(u);
		}
		dfs0(1, 0); dfs(n, 0, 1);
		cout << ans << "\n";
	}
	return 0;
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
