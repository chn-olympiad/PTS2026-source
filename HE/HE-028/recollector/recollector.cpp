#include<bits/stdc++.h>
#define int unsigned long long
#define R(x , y) memset(x , 0 , (y + 1) * sizeof(int))
#define C(x , y , z) memcpy(x , y , (z + 1) * sizeof(int))
using namespace std;

const int M = 5010 , P = 998244353;
int qpow(int x , int y){
	int r = 1;
	while(y){
		if(y & 1) r = r * x % P;
		x = x * x % P , y >>= 1;
	}
	return r;
}

int cid , T , n , inv[M];
vector<int> to[M];

int siz[M] , fa[M] , ans , p[M][M] , p_[M][M];
int sl[M] , ml[M] , st[M] , sz;
void dfs0(int u){
	siz[u] = 1;
	for(int v : to[u]) if(v != fa[u]) fa[v] = u , dfs0(v) , siz[u] += siz[v];
}

int f[30][M] , f_[M];

void sol(int L , int R , int u , int s , int c){
	int *U = f[c] , *V = f[c - 1];
	if(L == R){
		int v = st[L] , s_ = s + ml[v];
		for(int i = 1; i <= ml[v]; ++i) if(p[v][i])
			for(int j = 0; j <= s; ++j)
				(U[i + j] += V[j] * p[v][i] % P * i) %= P;
		for(int i = 1; i <= s_; ++i) (ans += P - U[i] * inv[i] % P * siz[v] % P) %= P;
		R(U , s_);
		for(int i = 1; i <= ml[v]; ++i) if(p[v][i])
			for(int j = 0; j <= s; ++j)
				(U[i] += V[j] * inv[i + j]) %= P;
		for(int i = 1; i <= ml[v]; ++i) (p[u][i] += U[i] * p[v][i] % P * i) %= P;
		R(U , ml[v]);
	} else{
		int mid = (L + R) >> 1 , s0 = s;
		C(U , V , s);
		for(int t = L; t <= mid; ++t){
			int v = st[t];
			for(int i = 1; i <= ml[v]; ++i) if(p[v][i])
				for(int j = 0; j <= s0; ++j)
					(f_[i + j] += U[j] * p[v][i]) %= P;
			s0 += ml[v] , C(U , f_ , s0) , R(f_ , s0);
		}
		sol(mid + 1 , R , u , s0 , c + 1);
		R(U , s0) , s0 = s , C(U , V , s);
		for(int t = R; t >  mid; --t){
			int v = st[t];
			for(int i = 1; i <= ml[v]; ++i) if(p[v][i])
				for(int j = 0; j <= s0; ++j)
					(f_[i + j] += U[j] * p[v][i]) %= P;
			s0 += ml[v] , C(U , f_ , s0) , R(f_ , s0);
		}
		sol(L , mid , u , s0 , c + 1) , R(U , s0);
	}
}
void solve(int u){
	if(siz[u] == 1){ ml[u] = p[u][1] = 1; return ; }
	sl[u] = ml[u] = 0;
	for(int v : to[u]) if(v != fa[u]) solve(v);
	sz = 0;
	for(int v : to[u]) if(v != fa[u]) st[++sz] = v , sl[u] += ml[v] , ml[u] = max(ml[u] , ml[v]);
	f[0][0] = 1 , sol(1 , sz , u , 0 , 1);
	for(int i = ml[u]; i; --i) p[u][i + 1] = p[u][i];
	p[u][1] = 0 , ++ml[u];
}

signed main(){
	for(int i = 1; i < M; ++i) inv[i] = qpow(i , P - 2);
	freopen("recollector.in" , "r" , stdin) , freopen("recollector.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>cid>>T;
	while(T--){
		cin>>n;
		for(int i = 1 , u , v; i < n; ++i)
			cin>>u>>v , to[u].push_back(v) , to[v].push_back(u);
		dfs0(1);
		for(int i = 2; i <= n; ++i) ans += siz[i];
		solve(1);
		cout<<ans<<'\n';
		ans = 0;
		for(int i = 1; i <= n; ++i)
			R(p[i] , ml[i]) , sl[i] = ml[i] = siz[i] = fa[i] = 0 , to[i].clear();
		for(int i = 1; i <= n; ++i) to[i].clear();
	}

	return 0;
}