#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5050 , MOD = 998244353;
int n , ans;
vector <int> a[MAXN];
int f[MAXN][MAXN] , g[MAXN][MAXN] , p[MAXN][MAXN] , tmp[MAXN];
int res[MAXN] , fa[MAXN] , sz[MAXN] , maxlen[MAXN] , lim[MAXN];
int inv[MAXN << 2];
int pos[MAXN][MAXN] , poscnt[MAXN];
void dfs(int now , int fapos){
	fa[now] = fapos , sz[now] = 1;
	for(int i : a[now]){
		if(i == fapos) continue;
		dfs(i , now);
		sz[now] += sz[i];
	}
	
	maxlen[now] = 0;
	if(a[now].size() - (fapos != 0) == 0){ //重链长度必定为1
		g[now][1] = 1;
		maxlen[now] = 1;
		return;
	}
	if(a[now].size() - (fapos != 0) == 1){ //儿子上方为轻边的概率为0，自身长度概率从儿子继承
		for(int i : a[now]){
			if(i == fapos) continue;
			for(int j = 1 ; j <= n ; j++) g[now][j] = g[i][j - 1];
			maxlen[now] = maxlen[i] + 1;
		}
		return;
	}

	int tmptot = 0;
	// cout << "-----------" << now << "-----------\n";
	for(int i : a[now]){ //处理p[i]
		if(i == fapos) continue;
		p[i][0] = 1;
		lim[i] = 0;
		for(int j : a[now]){ //加入j所在的重链
			if(j == i || j == fapos) continue;

			for(int t = 0 ; t <= lim[i] + maxlen[j] ; t++) tmp[t] = 0;
			for(int t1 = 0 ; t1 <= lim[i] ; t1++) for(int t2 = 1 ; t2 <= maxlen[j] ; t2++) tmp[t1 + t2] = (tmp[t1 + t2] + 1ll * p[i][t1] * g[j][t2] % MOD) % MOD;
			for(int t = 0 ; t <= lim[i] + maxlen[j] ; t++) p[i][t] = tmp[t];

			lim[i] += maxlen[j];
			// cout << j << ' ' << maxlen[j] << '\n';
		}
		poscnt[i] = 0;
		for(int t = 0 ; t <= lim[i] ; t++) if(p[i][t]) pos[i][++poscnt[i]] = t;
		maxlen[now] = max(maxlen[now] , maxlen[i] + 1);
		tmptot += maxlen[i];
	}

	for(int i : a[now]){ //转移f[i]
		if(i == fapos) continue;
		for(int j = 1 ; j <= maxlen[i] ; j++){
			for(int t = 1 ; t <= tmptot - maxlen[i] ; t++) f[i][j] = (f[i][j] + 1ll * t * inv[t + j] % MOD * p[i][t] % MOD) % MOD;
			// cout << "f[" << i << "][" << j << "] = " << f[i][j] << '\n';
		}
	}

	for(int i = 2 ; i <= maxlen[now] ; i++){ //转移g[now][i]
		for(int j : a[now]){
			if(j == fapos || !g[j][i - 1]) continue;
			int tmpres = 0;
			for(int tpos = 1 ; tpos <= poscnt[j] ; tpos++) tmpres = (tmpres + 1ll * (i - 1) * inv[i - 1 + pos[j][tpos]] % MOD * p[j][pos[j][tpos]] % MOD) % MOD;
			g[now][i] = (g[now][i] + 1ll * tmpres * g[j][i - 1] % MOD) % MOD;
		}
		// cout << "g[" << now << "][" << i << "] = " << g[now][i] << '\n';
	}
	return;
}
void init(){
	inv[1] = 1;
	for(int i = 2 ; i < (MAXN << 2) ; i++) inv[i] = 1ll * (MOD - MOD / i) * inv[MOD % i] % MOD;
	return;
}
int c , T;
int main(){
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	cin.tie(0) , cout.tie(0) , ios::sync_with_stdio(false);
	init();
	cin >> c >> T;
	while(T--){
		cin >> n;
		for(int i = 1 ; i <= n - 1 ; i++){
			int u , v;
			cin >> u >> v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		ans = 0;
		dfs(1 , 0);
		for(int i = 1 ; i <= n ; i++) for(int j = 1 ; j <= n ; j++) res[i] = (res[i] + 1ll * f[i][j] * g[i][j] % MOD) % MOD;
		for(int i = 1 ; i <= n ; i++){
			int now = i;
			while(now > 1){
				ans = (ans + res[now]) % MOD;
				now = fa[now];
			}
		}
		cout << ans << '\n';
		for(int i = 1 ; i <= n ; i++) a[i].clear() , res[i] = 0;
		memset(f , 0 , sizeof(f));
		memset(g , 0 , sizeof(g));
	}
	return 0;
}
/*
g++ recollector.cpp -std=gnu++14 -O2 -static -o recollector
./recollector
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