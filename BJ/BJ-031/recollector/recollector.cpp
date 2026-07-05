#include<bits/stdc++.h>
using namespace std;
#define pi pair<int, int>
#define ll long long
const int MAXN = 5005;
const ll MOD = 998244353;

int c, t, n, u, v, tot, V = 5000;
int siz[MAXN], dep[MAXN], d[MAXN], son[MAXN], e[MAXN];
ll f[5005][5005], g[5005], h[5005], I[5005], ans[5005];
vector<pi> G[MAXN];

ll Pow(ll a, ll b){
	ll res = 1;
	while (b){
		if (b&1) res = (res*a)%MOD;
		a = (a*a)%MOD;
		b >>= 1;
	} return res;
}

void cdq(int l, int r, int s, int u){
	if (l == r){
		int v = son[l], id = e[l];
		for (int k=1; k<=dep[v]; k++){
			for (int l=0; l<=s; l++){
				if (g[l] == 0) continue;
				ll w = g[l]*f[v][k]%MOD*k%MOD*I[l+k]%MOD;
				f[u][k+1] += w;
				ans[id] += w;
				if (f[u][k+1] >= MOD) f[u][k+1] -= MOD;
				if (ans[id] >= MOD) ans[id] -= MOD;
			}
		}
		return;
	}
	int mid = (l+r)/2, s_ = s;
	ll tg[5005] = {0};
	for (int l=0; l<=s_; l++) tg[l] = g[l];
	for (int j=l; j<=mid; j++){
		int vv = son[j];
		for (int l=0; l<=s_; l++) h[l] = g[l], g[l] = 0;
		for (int k=1; k<=dep[vv]; k++){
			for (int l=0; l<=s_; l++){
				if (h[l] == 0) continue;
				g[l+k] += f[vv][k]*h[l]%MOD;
				if (g[l+k] >= MOD) g[l+k] -= MOD;
			}
		}
		s_ += dep[vv];
	}
	cdq(mid+1, r, s_, u);
	for (int l=s+1; l<=s_; l++) g[l] = h[l] = 0; s_ = s;
	for (int l=0; l<=s_; l++) g[l] = tg[l], h[l] = 0;
	for (int j=mid+1; j<=r; j++){
		int vv = son[j];
		for (int l=0; l<=s_; l++) h[l] = g[l], g[l] = 0;
		for (int k=1; k<=dep[vv]; k++){
			for (int l=0; l<=s_; l++){
				if (h[l] == 0) continue;
				g[l+k] += f[vv][k]*h[l]%MOD;
				if (g[l+k] >= MOD) g[l+k] -= MOD;
			}
		}
		s_ += dep[vv];
	}
	cdq(l, mid, s_, u);
	for (int l=s+1; l<=s_; l++) g[l] = h[l] = 0; s_ = s;
	for (int l=0; l<=s_; l++) g[l] = tg[l], h[l] = 0;
}

void dfs(int node, int fa){
	siz[node] = 1;
	dep[node] = 1;
	int leaf = 1, mx = 0;
	for (int i=0; i<G[node].size(); i++){
		int u = node, v = G[node][i].first, id = G[node][i].second;
		if (v == fa) continue;
		dfs(v, u); siz[u] += siz[v]; leaf = 0;
		mx = max(mx, dep[v]);
		d[id] = v;
	}
	dep[node] += mx;
	for (int i=1; i<=dep[node]; i++) f[node][i] = 0;
	if (leaf == 1){
		f[node][1] = 1;
		return;
	}
	tot = 0;
	for (int i=0; i<G[node].size(); i++){
		int u = node, v = G[node][i].first, id = G[node][i].second;
		if (v == fa) continue;
		tot++; son[tot] = v; e[tot] = id;
	}
	g[0] = 1;
	cdq(1, tot, 0, node);
}

void clear(){
	for (int i=0; i<=n; i++) G[i].clear();
	for (int i=0; i<=n; i++) dep[i] = siz[i] = d[i] = ans[i] = g[i] = h[i] = 0;
	for (int i=0; i<=n; i++) for (int j=0; j<=n; j++) f[i][j] = 0;
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &c, &t); I[0] = 1;
	for (int i=1; i<=V; i++) I[i] = Pow(i, MOD-2);
	while (t--){
		scanf("%d", &n);
		for (int i=1; i<n; i++){
			scanf("%d%d", &u, &v);
			G[u].push_back({v, i});
			G[v].push_back({u, i});
		}
		dfs(1, 1);
		ll res = 0;
		for (int i=1; i<n; i++){
			res += (1ll+MOD-ans[i])*siz[d[i]]%MOD;
			if (res >= MOD) res -= MOD;
		}
		printf("%lld\n", res);
		clear();
	}
	//cerr << clock()*1.0/CLOCKS_PER_SEC << "\n";
	return 0;
}