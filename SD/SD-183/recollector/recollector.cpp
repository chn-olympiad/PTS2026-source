#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 5005 + 5, mod = 998244353;

int ksm (int a, int n) {
	int ans = 1;
	while (n) {
		if (n & 1) ans = ans * a % mod;
		a = a * a % mod;
		n >>= 1;
	}
	return ans;
}

int c, T, n, f[N][N], g[N][N], siz[N], d[N], tmp[N], res[N], inv[N];

vector <int> G[N];

bool cmp (int a, int b) {
	return d[a] > d[b];
}

void dfs (int u, int fa) {
	if (G[u].size() == 1 && G[u][0] == fa) {
		d[u] = 1;
		f[u][1] = 1;
		g[u][0] = 1;
		return;
	}
	d[u] = 1;
	g[u][0] = 1;
	siz[u] = 0;
	for (int v : G[u]) {
		if (v == fa) continue;
		dfs(v, u);
		d[u] = max(d[u], d[v] + 1);
		siz[u] += d[v];
	}
	
	sort(G[u].begin(), G[u].end(), cmp);
	
	for (int v : G[u]) {
		if (v == fa) continue;
		if (d[v] == siz[u]) {
			for (int j = 1; j <= d[v]; ++ j ) (f[u][j + 1] += f[v][j]) %= mod;
		} else {
			int now = 0;
			for (int w : G[u]) {
				if (w == fa || w == v) continue;
				for (int i = 1; i <= now + d[w]; ++ i ) tmp[i] = 0;
				for (int j = 1; j <= d[w]; ++ j )
				    for (int i = !now ? 0 : 1; i <= now; ++ i )
				        (tmp[i + j] += f[w][j] * g[u][i]) %= mod;
				    
				for (int i = 1; i <= now + d[w]; ++ i ) g[u][i] = tmp[i];
				now += d[w];
			}
			for (int j = 1; j <= d[v]; ++ j ) {
			    for (int i = 1; i <= siz[u] - d[v]; ++ i ) {
			    	(f[u][j + 1] += j * inv[i + j] % mod * f[v][j] % mod * g[u][i]) %= mod;
			    	(res[v] += i * inv[i + j] % mod * f[v][j] % mod * g[u][i]) %= mod;
				}   
	    	}	
		}
	}
	
//	for (int i = 1; i <= d[u]; ++ i ) cout << u << ' ' << i << ' ' << f[u][i] << endl;
	
	return;
} 

void DFS (int u, int fa) {
	for (int v : G[u]) {
		if (v == fa) continue;
		res[v] += res[u];
		DFS(v, u);
	}
	return;
}

signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

    ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
    
    cin >> c >> T;
    
    while (T -- ) {
    	cin >> n;
    	for (int i = 1; i <= n; ++ i ) G[i].clear(), inv[i] = ksm(i, mod - 2);
    	for (int i = 1, u, v; i < n; ++ i ) {
    		cin >> u >> v;
    		G[u].push_back(v);
    		G[v].push_back(u);
		}
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		memset(res, 0, sizeof(res));
		dfs(1, 0);
		DFS(1, 0);
		int ans = 0;
		for (int i = 1; i <= n; ++ i ) (ans += res[i]) %= mod;
		cout << ans << '\n';
	}
    
	return 0;
}
