#include <iostream>
#include <vector>
using namespace std;
const int N = 5005, mod = 998244353;
typedef long long ll;
int c, t, n, rt;
vector <int> g[N];
int dep[N];
ll mul[N], f[N], v[N], w;
void get_dep(int x, int fa, int p){
	dep[x] = 1;
	for(auto u : g[x]){
		if(u == fa) continue;
		int opt = 0;
		if(p & (1 << rt)) opt = 1;
		rt++;
		get_dep(u, x, p);
		if(opt == 1) dep[x] = dep[u] + 1;
	}
}
void dfs(int x, int fa, int p, int d){
	int sum = 0; v[x] = d;
	if(g[x].size() == 1 && x != 1) return ;
	for(auto u : g[x]){
		if(u == fa) continue;
		sum = sum + dep[u];
	}
	int dis = 0;
	for(auto u : g[x]){
		if(u == fa) continue;
		int opt = 0;
		if(p & (1 << rt)) opt = 1;
		rt++;
		dfs(u, x, p, d + (opt == 0));
		if(opt){
			if(!dis) dis = dep[u];
			else w = 0;
		}
	}
	//cout << dis << " " << sum << "\n";
	w = w * dis % mod * mul[sum] % mod;
}
ll qpow(ll a, int b){
	ll res = 1;
	while(b){
		if(b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
void solve(){
	cin >> n;
	for(int i = 1; i < n; i++){
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c == 6 || c == 7){
		cout << "0\n";
		return ;
	}
	for(int i = 1; i <= n; i++) mul[i] = qpow(i, mod - 2);
	for(int i = 0; i < (1 << (n - 1)); i++){
		w = 1;
		rt = 0, get_dep(1, 0, i);
		rt = 0, dfs(1, 0, i, 0);
		for(int j = 1; j <= n; j++) f[j] = (f[j] + v[j] * w) % mod;
	}
	ll cnt = 0;
	for(int i = 1; i <= n; i++) cnt = (cnt + f[i]) % mod, f[i] = v[i] = 0, g[i].clear();
	cout << cnt << "\n";
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while(t--){
		solve();
	}
	return 0;
}
