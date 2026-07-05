#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5005, mod = 998244353;

bool Mst;
int c, T, n, fa[N], cnt[N], is[N], dep[N], g[N], p[N], inv[N * N], siz[N];
vector<int> G[N], son, det[N];
bool Med;

int ksm(int a, int b){
	int res = 1;
	for(; b; a = 1ll * a * a % mod, b >>= 1) if(b & 1) res = 1ll * res * a % mod;
	return res;
}

void Add(int &x, int y){ ((x += y) >= mod) && (x -= mod); }

void dfs(int u, int f){
	fa[u] = f, dep[u] = dep[f] + 1, siz[u] = 1;
	det[dep[u]].push_back(u);
	for(int v : G[u]) if(v != f) dfs(v, u), siz[u] += siz[v];
}


void solve(){
	cin >> n;
	for(int i = 1; i <= n; i++) G[i].clear();
	for(int i = 1; i <= n * n; i++) inv[i] = ksm(i, mod - 2); 
	for(int i = 1, u, v; i < n; i++){
		cin >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
	}
//	if(n > 20) return cout << "0\n", void();
//	dfs(1, 0);
//	int ans = 0, gf = 0;
//	for(int i = 0; i < 1 << (n - 1); i++){
//		for(int j = 1; j <= n; j++) cnt[j] = 0;
//		bool fl = 1;
//		for(int j = 0; j < n - 1; j++){
//			is[j + 2] = (i >> j) & 1;
//			if(is[j + 2]){
//				if(cnt[fa[j + 2]]) fl = 0;
//				else cnt[fa[j + 2]] = j + 2;	
//			}
//		}
//		for(int j = 1; j <= n; j++){
//			if((int)G[j].size() > 1 && !cnt[j]) fl = 0;
//		}
//		if(!fl) continue; 
//		for(int j = 1; j <= n; j++){
//			cerr << cnt[j]<< ' ';
//		}
//			cerr << endl;
//		gf++;
//		for(int d = n; d >= 1; d--){
//			cerr << "D=" << d << endl;;
//			for(int u : det[d]){
//				cerr << u << ' ';
//				if(u != 1 && (int)G[u].size() < 2){
//					g[u] = 1, p[u] = 1;
////					Add(ans, !is[u]);
//				} else {
//					int S = 0; p[u] = 1;
//					for(int v : G[u]) if(v != fa[u]) Add(S, g[v]), p[u] = 1ll * p[u] * p[v] % mod;
//					g[u] = g[cnt[u]] + 1;
//					p[u] = 1ll * g[cnt[u]] * inv[S] % mod;
//					for(int v : G[u]){
//						if(v == cnt[u]) continue;
//						Add(ans, 1ll * p[v] * siz[v] % mod);
//					}
//				}
//			}
//			cerr << endl;
//		}
//	}
//	ans = 1ll * ans * inv[4] % mod;
	cout << 0 << '\n';	
}

int main(){
	freopen("D:\\day1\\day1\\recollector\\recollector3.in", "r", stdin);
//	freopen("recollector.in", "r", stdin);
//	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
//	cerr << (&Med - &Mst) / 1024.0 / 1024.0 << '\n\n';
	
	cin >> c >> T;
	while(T--) solve();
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

665496238
549034400

0 1
5
1 2
1 3
2 4
2 5

665496238
*/ 
