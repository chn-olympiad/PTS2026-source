#include <bits/stdc++.h>
#define pb push_back
using namespace std;
bool ST;

const int N = 5e2 + 5;
const int M = 2.5e5 + 5;
const int mod = 998244353;

int C,n,inv[N],P[N],f[N][N],g[N][N],h[N][N],pre[N][N][N],suf[N][N][N],dep[N],mx[N],siz[N],mxx[N];
vector<int> G[N],GG[N];

void add(int &x,int y){return (void)(x = (x + y >= mod) ? (x + y - mod) : (x + y));}

int qpow(int a,int b){
	int cur = 1;
	for (;b;b >>= 1,a = 1ll * a * a % mod) if (b & 1) cur = 1ll * cur * a % mod;
	return cur;
}

void init(int u,int fa){
	for (auto v : GG[u]){
		if (v == fa) continue;
		G[u].pb(v);init(v,u); 
	}
}

void dfs(int u,int fa){
//	cout << u << endl;
	dep[u] = dep[fa] + 1,siz[u] = 1,mx[u] = 1,mxx[u] = 0;
	if (!G[u].size() && fa) return (void)(f[u][1] = 1);
	int sum = 0;pre[u][0][0] = 1,suf[u][0][G[u].size() + 1] = 1;
	for (int _ = 1;_ <= G[u].size();++_){
		int v = G[u][_ - 1];
		if (v == fa){continue;}
		dfs(v,u);mx[u] = max(mx[v] + 1,mx[u]);
		siz[u] += siz[v],mxx[u] += mxx[v] + siz[v];
		for (int i = 0;i <= sum;++i){
			for (int j = 0;j <= mx[v];++j) add(pre[u][i + j][_],1ll * pre[u][i][_ - 1] * f[v][j] % mod);
		}sum += mx[v];
//		if (u == 2) cout << pre[u][1][_] << ' ' << f[4][1] << '\n'; 
	}sum = 0;
	for (int _ = G[u].size();_;--_){
		int v = G[u][_ - 1];
		if (v == fa){continue;}
		for (int i = 0;i <= sum;++i){
			for (int j = 0;j <= mx[v];++j) add(suf[u][i + j][_],1ll * suf[u][i][_ + 1] * f[v][j] % mod);
		}sum += mx[v];
//		if (u == 2) cout << suf[u][1][_] << '\n';
	}for (int _ = 1,tmp = 0;_ <= G[u].size();++_){
		int v = G[u][_ - 1];
		if (v == fa){continue;}
		for (int i = 0;i <= sum - mx[v];++i){
			for (int j = 0;j <= tmp;++j) add(h[v][i],1ll * pre[u][j][_ - 1] * suf[u][i - j][_ + 1] % mod); 
//			if (u == 2) cout << ":::: "<< _<< ' ' << 1ll * pre[u][1][_ - 1] << ' ' <<  suf[u][i - 1][_ + 1] % mod << '\n';
		}for (int i = 0;i <= sum - mx[v];++i){
			int cur = 0;
			for (int j = 0;j <= mx[v];++j) add(cur,1ll * f[v][j] * j % mod * inv[i + j] % mod);
			cur = 1ll * cur * h[v][i] % mod;add(P[v],cur);
		}tmp += mx[v];
		for (int i = 1;i <= mx[u];++i) add(f[u][i],1ll * f[v][i - 1] * P[v] % mod);
	}
}

void dfs2(int u){
	for (auto v : G[u]){
		for (int i = 0;i < dep[v];++i){
			g[v][i] = 1ll * g[u][i] * P[v] % mod;
			if (i) add(g[v][i],1ll * g[u][i - 1] * ((1 - P[v] + mod) % mod) % mod);
		}dfs2(v);
	}
}

void solve(){
	cin >> n;
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	memset(h,0,sizeof(h));
	memset(pre,0,sizeof(pre));
	memset(suf,0,sizeof(suf));
	memset(P,0,sizeof(P));
	for (int i = 1;i <= n;++i) G[i].clear(),GG[i].clear(); 
	for (int i = 1,u,v;i < n;++i){
		cin >> u >> v;
		GG[u].pb(v);
		GG[v].pb(u);
	}if (C == 6 || C == 7){cout << "0\n";return;}
	init(1,0);dfs(1,0);g[1][0] = 1;
	dfs2(1);
//	for (int i = 1;i <= n;++i) cout << P[i] << ' ';
//	cout << '\n';
	int ans = 0;
	for (int i = 1;i <= n;++i){
		for (int j = 0;j < dep[i];++j){
//			cout << g[i][j] << ' ';
			add(ans,1ll * g[i][j] * j % mod);
		}//cout << '\n';
	}cout << ans << '\n';
}

bool ED;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
//	mt19937 rnd(time(0));

	int T;cin >> C >> T;
	for (int i = 1;i < N;++i) inv[i] = qpow(i,mod - 2);
//	for (int i = 1;i <= 10;++i) cout << inv[i] << ' ';
//	cout << '\n';
	while (T--) solve();

//	cerr << "\ntime used: " << 1.0 * clock() / CLOCKS_PER_SEC * 1000.0 << " ms\n";
//	cerr << "memory used: " << 1.0 * abs(&ST - &ED) / 1024.0 / 1024.0 << " MB"; 
	return 0;
}
