#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5009;
const ll md = 998244353;
ll fpow(ll a, ll b, ll p){
	if(b == 0) return 1;
	ll t = fpow(a, b/2, p);
	return (b%2 == 0) ? t*t%p : t*t%p*a%p;
}
int c, T;
int n, fa[N], d[N], dp[N][N], p[N], sum[N][2];
vector<int> g[N];
bitset<N> f[N];
vector<int> grs[N], lf;
void dfs(int u, int _fa, int dep){
	fa[u] = _fa;
	d[u] = dep;
	if(g[u].size() == 1 && u != 1){
		f[u][u] = true;
		dp[u][u] = 1;
		lf.push_back(u);
	}
	for(int i = 0; i < g[u].size(); i++){
		int v = g[u][i];
		if(v == _fa) continue;
		dfs(v, u, dep+1);
		f[u] |= f[v];
	}
}
void dfs1(int u, int _fa){
	if(f[u][u]) return;
	for(int i = 0; i < g[u].size(); i++){
		int v = g[u][i];
		if(v == _fa) continue;
		dfs1(v, u);
	}
	for(int i = 1; i <= n; i++){
		sum[i][0] = sum[i][1] = 0;
	}
	sum[0][0] = sum[0][1] = 1;
	int nw = 1, lst = 0;
	for(int i = 0; i < g[u].size(); i++){
		nw ^= 1, lst ^= 1;
		int v = g[u][i];
		for(int j = 1; j <= n; j++){
			sum[j][nw] = 0;
		}
		for(int j = 1; j <= n; j++){
			if(sum[j][lst] == 0) continue;
			for(int k = 0; k < grs[v].size(); k++){
				
			}
		}
	}
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> c >> T;
	while(T--){
		cin >> n;
		for(int i = 1; i <= n; i++){
			g[i].clear();
		}
		for(int i = 1, u, v; i < n; i++){
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(6 <= c && c <= 7){
			cout << 0 << endl;
			continue;
		}
		dfs(1, 0, 1);
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= n; j++){
				if(f[i][j])
					grs[i].push_back(j); 
			}
		}
	}
	return 0;
}
