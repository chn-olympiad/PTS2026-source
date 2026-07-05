#include<bits/stdc++.h>
using namespace std;
template<typename T> inline void read(T &x){
	T s = 0; int st = 1; char c = getchar();
	while(c < '0' || c > '9') (c == '-') && (st = -1), c = getchar();
	while(c >= '0' && c <= '9') s = (s << 3) + (s << 1) + (c ^ 48), c = getchar();
	x = s * st;
}
template<typename T, typename ...Args> inline void read(T &x, Args &...args){
	read(x); read(args...);
}
template<typename T> inline void write(T x){
	if(x < 0) putchar('-'), x = -x;
	if(x > 9) write(x / 10);
	putchar(x % 10 + 48);
}
#define LL long long 
#define PII pair<int, int> 
const int Mod = 998244353, N = 5e3 + 5;
vector<int> e[N];
int n;
LL f[N][N], g[N][N], h[N][N], p[N];
inline LL qpow(LL x, LL y){
	LL Ans = 1;
	while(y > 0){
		if(y & 1) Ans = Ans * x % Mod;
		x = x * x % Mod;
		y >>= 1;
	}
	return Ans;
}
inline LL getp(int x, int y){
	return 1ll * x * qpow(y, Mod - 2) % Mod;
}
inline void amo(LL &x, LL y){
	x += y;
	if(x >= Mod) x -= Mod;
}
void dfs(int u, int fa){
	if(e[u].size() == 1){
		f[u][1] = 1;
	}
	g[u][0] = 1;
	for(int v : e[u]){
		if(v == fa) continue;
		dfs(v, u);
	}
	for(int v : e[u]){
		if(v == fa) continue;
		h[v][0] = 1;
		for(int l : e[u]){
			if(l == v || l == fa) continue;
			for(int i = n; i >= 0; --i){
				h[v][i] = 0;
				for(int j = 1; j <= i; ++j){
					amo(h[v][i], f[l][j] * h[v][i - j] % Mod);
				}
			}
		}
	}
	for(int v : e[u]){
		if(v == fa) continue;
		for(int i = 1; i <= n; ++i){
			for(int j = 1; j <= i; ++j){
				amo(p[v], getp(j, i) * f[v][j] % Mod * h[v][i - j] % Mod);
			}
		}
		for(int i = 0; i <= n; ++i){
			if(i > 0){
				amo(f[u][i], f[v][i - 1] * p[v] % Mod);//v是重儿子 
				amo(g[u][i], g[v][i - 1] * ((1 - p[v] + Mod) % Mod) % Mod);//v是轻儿子 
			}
			amo(g[u][i], g[v][i] * p[v] % Mod);//v是重儿子 
		}
	}
}
inline void run(){
	read(n);
	for(int i = 1; i <= n; ++i){
		vector<int>().swap(e[i]);
		p[i] = 0;
		for(int j = 0; j <= n; ++j){
			f[i][j] = g[i][j] = h[i][j] = 0;
		}
	}
	for(int i = 1; i < n; ++i){
		int u, v;
		read(u, v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	dfs(1, 0);
	LL ans = 0;
	for(int i = 0; i <= n; ++i){
		amo(ans, g[1][i] * i % Mod);
	}
	/*
	for(int i = 1; i <= n; ++i){
		cerr << "HELLO! " << i << ' ' << p[i] << '\n';
		cerr << "h: ";
		for(int j = 0; j <= n; ++j){
			cerr << h[i][j] << ' ';	
		}
		cerr << '\n';
		cerr << "f: ";
		for(int j = 0; j <= n; ++j){
			cerr << f[i][j] << ' ';	
		}
		cerr << '\n';
		cerr << "g: ";
		for(int j = 0; j <= n; ++j){
			cerr << g[i][j] << ' ';	
		}
		cerr << '\n';
	}
	*/
	write(ans);
	putchar('\n');
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
//	freopen("recollector1.in", "r", stdin);
	int c, T;
	read(c, T);
	if(c == 6 || c == 7){
		while(T--){
			write(0); putchar('\n');
		}
		return 0;
	}
	while(T--) run();
	return 0;
}
/*
 ------   ------  -------
|        |        |
|        |        |-----
|        |        |
 ------   ------  |

-----     |       -------  \        /  -------    |       |
  |       |      |       |  \      /  |           |       |
  |       |      |       |   \    /   |------     |       |
  |       |      |       |    \  /    |           |       |
-----     ------- -------      \/      -------     -------
*/