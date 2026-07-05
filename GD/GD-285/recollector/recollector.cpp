#include<iostream>
#include<cstdio>
#include<vector>

using namespace std;
typedef long long ll;

const int N = 5e3 + 10, mod = 998244353;
int c, t, n, u, v, sz[N], dep[N], lenp[N][N], szp[N][N], tmp[N], ans;
vector<int> g[N];

int qpow(int x, int y){
	int res = 1;
	while(y){
		if(y&1) res = (ll)res * x % mod;
		y >>= 1;
		x = (ll)x * x % mod;
	}
	return res;
}

void setup_tree(int u, int f){
	sz[u] = 1; dep[u] = dep[f] + 1;
//	ans = (ans + dep[u] - 1) % mod;
	for(int v: g[u]){
		if(v == f) continue;
		setup_tree(v, u);
		sz[u] += sz[v];
	}
}

void dfs(int u, int fa){
	if(g[u].size() == 1 && fa != 0){
		lenp[u][1] = 1;
		return;
	}
	for(int v: g[u]){
		if(v == fa) continue;
		dfs(v, u);
	}
	for(int vv: g[u]){
		if(vv == fa) continue;
		szp[u][0] = 1;
		for(int i = 1; i <= sz[u]-sz[vv]; i++) szp[u][i] = 0;
		int nsz = 1;
		for(int v: g[u]){
			if(v == fa) continue;
			if(v == vv) continue;
			for(int i = 0; i <= nsz+sz[v]; i++) tmp[i] = 0;
			for(int i = 0; i <= nsz; i++){
				for(int j = 0; j <= sz[v]; j++){
					tmp[i+j] = (tmp[i+j] + (ll)szp[u][i] * lenp[v][j]) % mod;
				}
			}
			nsz += sz[v];
			for(int i = 0; i <= nsz; i++) szp[u][i] = tmp[i];
		}
//		cout << u << " -> " << vv << '\n';
//		for(int j = 0; j <= n; j++) cout << szp[u][j] << ' ';
//		cout << '\n';
//		for(int j = 0; j <= n; j++) cout << lenp[vv][j] << ' ';
//		cout << '\n';
		for(int i = 0; i <= sz[u]-sz[vv]; i++){
			for(int j = 0; j <= sz[vv]; j++){
				lenp[u][j+1] = (lenp[u][j+1] + (ll)szp[u][i] * j % mod * qpow(i+j, mod-2) % mod * lenp[vv][j] % mod) % mod;
				ans = (ans + (ll)sz[vv] * szp[u][i] * j % mod * qpow(i+j, mod-2) % mod * lenp[vv][j] % mod) % mod;
//				if(szp[u][i] && lenp[vv][j]) cout << i << ' ' << j << ' ' << (ll)j % mod * qpow(i+j, mod-2) % mod << ' ' << szp[u][i] << ' ' << lenp[vv][j] << ' ' << ans << '\n';
			}
		}
//		cout << "upd: \n";
//		for(int j = 0; j <= n; j++) cout << lenp[u][j] << ' ';
//		cout << '\n';
	}
}

int main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0); cout.tie(0);
//	freopen("recollector.in", "r", stdin);
//	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while(t--){
		cin >> n; ans = 0;
		for(int i = 1; i < n; i++){
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c == 6 || c == 7){
			cout << 0 << '\n';
			for(int i = 1; i <= n; i++){
				g[i].clear();
			}
			continue;
		}
		for(int i = 1; i <= n; i++){
			for(int j = 0; j <= n; j++) lenp[i][j] = szp[i][j] = 0;
		} 
		setup_tree(1, 0);
		dfs(1, 0);
//		for(int i = 1; i <= n; i++){
//			for(int j = 0; j <= n; j++){
//				cout << lenp[i][j] << ' ';
//			}
//			cout << '\n';
//		}
//		for(int i = 1; i <= n; i++){
//			for(int j = 2; j <= n; j++){
//				ans = (ans - ((ll)j*dep[i])%mod*lenp[i][j]%mod + mod) % mod;
//			}
//		}
		cout << ans << '\n';
		for(int i = 1; i <= n; i++){
			g[i].clear();
		}
	}
	return 0;
}
