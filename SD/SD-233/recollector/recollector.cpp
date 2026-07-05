#include <bits/stdc++.h>
using namespace std;
#define getc getchar
inline long long read(){
	char c = getc() , f = 1;
	while (c > '9' || c < '0'){
		if (c == '-')f = -1;
		c = getc();
	}
	long long p = 0;
	while (c >= '0' && c <= '9'){
		p = p * 10 + c - '0';
		c = getc();
	}
	return p * f;
}
const long long mod = 998244353;
inline long long qpow(long long n , int p = mod - 2){
	long long ans = 1;
	while (p){
		if (p & 1)ans = ans * n % mod;
		n = n * n % mod;
		p >>= 1;
	}
	return ans;
}
struct edge{int to , nxt;}e[10005];
int head[5005] , cnt , n , _id , siz[5005];
long long f[5005][5005] , g[5005][5005] , h[5005] , hh[5005] , ans , inv[5005];
vector <int> vv[5005];
inline void add(int u , int v){
	e[++cnt].to = v;
	e[cnt].nxt = head[u];
	head[u] = cnt;
}
void dfs(int u , int fa){
	siz[u] = 1;
	int sn = 0;
	for (int i = head[u];i;i = e[i].nxt){
		int to = e[i].to;
		if (to != fa){
			dfs(to , u);
			siz[u] += siz[to];
			sn++;
		}
	}
	if (!sn)f[u][1] = 1;
	for (int i = head[u];i;i = e[i].nxt){
		int v = e[i].to;
		if (v != fa){
			for (int i = 0;i <= siz[u];++i)h[i] = 0;
			h[0] = 1;
			vector <int> gg;
			gg.push_back(0);
			for (int i = head[u];i;i = e[i].nxt){
				int to = e[i].to;
				if (to != fa && to != v){
					for (int i : vv[to]){
						for (int j : gg){
							hh[i + j] += h[j] * f[to][i] % mod;
						}
					}
					gg.clear();
					for (int i = 0;i <= siz[u];++i){
						h[i] = hh[i] % mod;
						hh[i] = 0;
						if (h[i])gg.push_back(i);
					}
				}
			}
			for (int x : vv[v]){
				for (int sum : gg){
					long long p = f[v][x] * h[sum] % mod * x % mod * inv[sum + x] % mod;
					f[u][x + 1] += p;
					g[u][x + 1] += p * (siz[u] - 1 - siz[v]) % mod;
				}
			}
		}
	}
	for (int i = 0;i <= siz[u];++i){
		f[u][i] %= mod;
		g[u][i] %= mod;
		ans += g[u][i];
		if (f[u][i])vv[u].push_back(i);
	}
}
signed main(){
	freopen ("recollector.in" , "r" , stdin);
	freopen ("recollector.out" , "w" , stdout);
	_id = read();
	int ___ = read();
	for (int i = 1;i <= 5000;++i)inv[i] = qpow(i);
	while (___--){
		n = read();
		cnt = 0;
		ans = 0;
		for (int i = 1;i <= n;++i){
			head[i] = 0;
			vv[i].clear();
			for (int j = 0;j <= n;++j)f[i][j] = g[i][j] = 0;
		}
		for (int i = 1;i < n;++i){
			int u = read() , v = read();
			add(u , v);
			add(v , u);
		}
		dfs(1 , 0);
		printf ("%lld\n" , (ans % mod + mod) % mod);
	}
	return 0;
}
/*
g++ recollector.cpp -o a -Wall -std=gnu++14 -O2

Win@2026SX_Day1#AK!

10 : 09

Good Luck!

*/
