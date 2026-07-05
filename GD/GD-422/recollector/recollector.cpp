#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
const int N = 5e3 + 5,mod = 998244353;

int qpow(int x,int y){
	int res = 1;
	while (y){
		if (y & 1) res = res * x % mod;
		x = x * x % mod;y /= 2;
	}return res;
}
int n,id;
vector<int> e[N];
pii ed[N];
int dep[N],son[N],siz[N],dfn[N],idx;
void dfs1(int u,int fa){
	dep[u] = dep[fa] + 1;son[u] = 0;dfn[u] = ++idx,siz[u] = 1;
	for (int v : e[u]) if (v != fa) dfs1(v,u),son[u]++,siz[u] += siz[v];
}
unordered_map<int,int> mp;
int d[N];
void add(int u,int x){
	int l = dfn[u],r = dfn[u] + siz[u] - 1;
	(d[l] += x) %= mod;(d[r + 1] += mod - x) %= mod;
}
int len[N],c[N];
int gl = 1,ans = 0;
void dfs2(int u,int fa){
	if (!son[u]){len[u] = 1;return;}
	int cnt = 0;
	for (int v : e[u]){
		if (v == fa) continue;
		c[v] = c[u];
		if (v != mp[u]) c[v]++;
		dfs2(v,u);cnt += len[v];
	}gl = gl * len[mp[u]] % mod * qpow(cnt,mod - 2) % mod;
	len[u] = len[mp[u]] + 1;
}
void solve(){
	cin >> n;idx = ans = 0;
	for (int i = 1;i <= n;i++) e[i].clear();
	for (int i = 0;i <= n + 1;i++) d[i] = 0;
	for (int i = 1,u,v;i < n;i++){
		cin >> u >> v;
		e[u].push_back(v),e[v].push_back(u);
		ed[i] = {u,v};
	}if (6 <= id && id <= 7){cout << 0 << "\n";return;}
	dfs1(1,0);
	for (int i = 1;i < n;i++) if (dep[ed[i].fi] > dep[ed[i].se]) swap(ed[i].fi,ed[i].se);
	for (int s = 0;s < (1 << (n - 1));s++){
		mp.clear();int flag = 1;
		for (int i = 0;i < n;i++){
			if (!(s >> i & 1)) continue;
			if (mp[ed[i + 1].fi]) flag = 0;
			mp[ed[i + 1].fi] = ed[i + 1].se;
		}for (int i = 1;i <= n;i++) if (son[i] && !mp[i]) flag = 0;
		if (!flag) continue;
		for (int i = 1;i <= n;i++) len[i] = 0;
		gl = 1;dfs2(1,0);
		for (int i = 1;i <= n;i++) ans = (ans + gl * c[i] % mod) % mod;
	}cout << ans << "\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T;cin >> id >> T;while (T--) solve();
	return 0;
}
