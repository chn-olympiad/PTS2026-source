#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 210, M = 998244353;

int c, t, n, maxd[N], d[N], a[N], l[N], sz[N], mind[N];
ll g[N][N], h[N], ans, inv[5010];
vector<int> e[N];

void dfs1(int u, int fa){
	maxd[u] = d[u] = d[fa] + 1, sz[u] = 1, mind[u] = 1e9;
	for(auto v : e[u]){
		if(v == fa) continue;
		dfs1(v, u);
		sz[u] += sz[v];
		maxd[u] = max(maxd[v], maxd[u]);
		mind[u] = min(mind[u], mind[v]);
	}
	if(mind[u] == 1e9) mind[u] = d[u];
	//cout << u << ' ' << maxd[u] << ' ' << d[u] << ' ' << sz[u] << '\n';
}

void dfs3(int x, int cnt, int sum, ll p){
	if(x == cnt + 1){
		for(int i = 1;i <= cnt;i++){
			h[a[i]] = (h[a[i]] + p * l[i] % M * inv[sum]) % M;
			//cout << p << ' ' << a[i] << ' ' << l[i] << ' ' << h[a[i]] << '\n';
		}
		//cout << '\n';
		return;
	}
	
	for(int i = mind[a[x]] - d[a[x]] + 1;i <= maxd[a[x]] - d[a[x]] + 1;i++){
		l[x] = i;
		dfs3(x + 1, cnt, sum + i, p * g[a[x]][l[x]] % M);
	}
}

void dfs2(int u, int fa){
	for(auto v : e[u]){
		if(v == fa) continue;
		dfs2(v, u);
	}
	int cnt = 0;
	for(auto v : e[u]){
		if(v == fa) continue;
		a[++cnt] = v;
	}
	if(cnt == 1) h[a[1]] = 1;
	else dfs3(1, cnt, 0, 1);
	for(auto v : e[u]){
		if(v == fa) continue;
		for(int i = mind[u] - d[u] + 1;i <= maxd[u] - d[u] + 1;i++){
			g[u][i] = (g[u][i] + g[v][i - 1] * h[v]) % M;
		}
		ans = (ans + (1 - h[v] + M) * sz[v] % M) % M;
	}
	
	if(maxd[u] == d[u]) g[u][1] = 1;
}

ll Q_mi(ll a, ll b){
	ll mul = 1;
	while(b){
		if(b & 1) mul = mul * a % M;
		b >>= 1;
		a = a * a % M;
	}
	return mul;
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	
	//cout << Q_mi(3, M - 2) % M;
	
	cin >> c >> t;
	for(int i = 1;i <= 5000;i++) inv[i] = Q_mi(i, M - 2);
	//cout << (5 * inv[16] % M + inv[3]) % M << '\n';
	while(t--){
		cin >> n;
		bool flag = 0;
		ans = 0;
		for(int i = 1, u, v;i < n;i++){
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
			if(v != u + 1) flag = 1;
		}
		if(!flag){
			cout << "0\n";
		} else {
			dfs1(1, 0);
			dfs2(1, 0);
			//cout << g[9][5] << ' ' << g[9][6] << '\n';
			cout << ans << '\n';
		}
		
		for(int i = 1;i <= n;i++){
			e[i].clear();
		}
		memset(g, 0, sizeof(g));
		memset(h, 0, sizeof(h));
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
