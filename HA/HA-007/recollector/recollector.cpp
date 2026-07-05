#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
#define db double
#define pir pair<int, int>
#define fs first
#define sc second
#define Ciallo true
#define MAXN 5010
#define mod 998244353
#define add(x, y) x = (x + (y)) % mod
ll read(){
	ll f = 1, s = 0;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		s = s * 10 + c - '0';
		c = getchar();
	}
	return f * s;
}

ll fpow(ll bas, ll ex = mod - 2){
	ll ret = 1;
	while(ex){
		if(ex & 1)ret = ret * bas % mod;
		bas = bas * bas % mod;
		ex >>= 1;
	}
	return ret;
}

vector <int> e[MAXN];
ll f[2][MAXN], _f[2][MAXN];
ll p[MAXN][MAXN], _p[MAXN][MAXN];
ll g[MAXN][MAXN],mxlen[MAXN],siz[MAXN],dep[MAXN];
ll ans = 0;
ll fp[MAXN * 2];

void dfs(int x, int fa){
	int cs = e[x].size() - (x != 1);
	dep[x] = dep[fa] + 1; 
	siz[x] = 1;
	
	if(cs == 0){
		g[x][1] = 1;
		mxlen[x] = 1;
		add(ans, dep[x] - 1 + mod);
		return;
	}
	
	for(auto y : e[x]){
		if(y == fa)continue;
		dfs(y, x);
		siz[x] += siz[y];
	}
	
	f[0][0] = 1;
	int flen = 0;
	for(auto y : e[x]){
		if(y == fa)continue;
		
		for(int i = 0;i <= flen; ++i){
			for(int j = 1;j <= mxlen[y]; ++j){
				add(_f[1][i + j], f[1][i] * g[y][j] % mod);
				add(_f[1][i + j], f[0][i] * g[y][j] % mod * j % mod * siz[y] % mod);
				add(_f[0][i + j], f[0][i] * g[y][j] % mod);
				add(_p[j + 1][i + j], f[0][i] * g[y][j] % mod * j % mod);
				for(int k = 1; k <= mxlen[x]; ++k){
					add(_p[k][i + j], p[k][i] * g[y][j] % mod);
				}
			}
		}	
		flen += mxlen[y];
		mxlen[x] = max(mxlen[x], mxlen[y] + 1);
		for(int i = 0;i <= flen; ++i){
			f[0][i] = _f[0][i], f[1][i] = _f[1][i];
			_f[0][i] = _f[1][i] = 0;
			for(int k = 1;k <= mxlen[x]; ++ k){
				p[k][i] = _p[k][i];
				_p[k][i] = 0;
			}
		}
		
	}
	
	for(int i = 0;i <= flen; ++i){
		add(ans, mod - f[1][i] * fp[i] % mod);
	}
	for(int i = 1;i <= mxlen[x]; ++i){
		for(int j = 0;j <= flen; ++j){
			add(g[x][i], p[i][j] * fp[j] % mod);
		}
	}
	add(ans, dep[x] + mod - 1);
}

int n,T,op;
void work(){
	n = read();
	for(int i = 1; i < n; ++i){
		int x = read(),y = read();
		e[x].push_back(y);
		e[y].push_back(x);
	}	
	dfs(1, 0);
	
	cout << ans << endl;
}

void clearall(){
	for(int i = 1;i <= n; ++i){
//		cerr << i << " : ";
		for(int j = 0;j <= mxlen[i]; ++j){
//			cerr << g[i][j] << " ";
			g[i][j] = 0;	
		}
//		cerr << endl;
		siz[i] = dep[i] = mxlen[i] = 0;
		e[i].clear();
	}
//	cerr << "------------\n";
	ans = 0;
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	for(int i = 0;i <= 10000; ++i)fp[i] = fpow(i);
	cerr << "done init fp\n";
	op = read(), T = read();
	while(T --){
//		cerr << T << endl;
		work();
		clearall();
	}
	
	return 0;
}

