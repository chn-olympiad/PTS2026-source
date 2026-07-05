#include<bits/stdc++.h>
#define int long long
#define ll long long
#define PII pair<int, int>
#define Kg putchar(' ')
#define Ed putchar('\n')
//bool __begin__;
using namespace std;
const ll N = 5010, inf = 1e9, INF = 1e18, p = 998244353;
template<class T> inline void read(T &x){x = 0;int f = 1;char ch = getchar();for(; ch < '0' || ch > '9'; ch = getchar()){if(ch == '-'){f = -1;}}for(; ch >= '0' && ch <= '9'; ch = getchar()){x = (x << 3) + (x << 1) + (ch ^ 48);}x *= f;}
template<class T> inline void print(T x){if(x < 0){putchar('-'), print(-x);}else if(x < 10){putchar(x ^ 48);}else{print(x / 10), putchar(x % 10 + '0');}}
struct Graph{
	int hd[N], cnt;
	struct edge{int nt, to;}e[N * 2];
	void clear(int n){for(int i = 1; i <= n; i++){hd[i] = 0;}for(int i = 1; i <= cnt; i++){e[cnt] = {0, 0};}cnt = 0;}
	void add(int x, int y){e[++cnt] = {hd[x], y};hd[x] = cnt;}
	#define Son(G, u) for(int ik = G.hd[u], v = G.e[ik].to; ik; ik = G.e[ik].nt, v = G.e[ik].to)
}G;
int ksm(int a, int b, int p){
	a %= p;
	int ans = 1;
	while(b){
		if(b & 1) (ans *= a) %= p;
		(a *= a) %= p;
		b >>= 1;
	}return ans % p;
}
int c, T, n;
//int ans;
int P[N][N];
int siz[N];
int E[N][N];
int sp[N][N];
int sE[N];
void dfs(int u, int F){
	siz[u] = 1;
	int su = 0, sum = 0;
	sp[u][0] = 1;
	Son(G, u){
		if(v == F) continue;
		dfs(v, u);
		for(int i = siz[u]; i >= 0; i--){
			for(int j = 1; j <= siz[v]; j++){
				(sp[u][i + j] += sp[u][i] * P[v][j] % p) %= p;
			}sp[u][i] = 0;
//			(su += P[v][i] * i % p) %= p;
		}siz[u] += siz[v];
		sum += sE[v];
	}
//	su = ksm(su, p - 2, p);
	if(siz[u] == 1){
		P[u][1] = 1;
	}
	print(u), Ed;
	for(int i = 0; i <= siz[u]; i++){
		if(sp[u][i]){
			print(i), Kg, print(sp[u][i] * 60 % p), puts("/60");
		}
	}
	Son(G, u){
		if(v == F) continue;
		for(int i = 0; i <= siz[u]; i++){
			for(int j = 1; j <= siz[v]; j++){
				(sp[u][i + j] += p - sp[u][i] * P[v][j] % p) %= p;
			}
//			(P[u][i + 1] += P[v][i] * i % p * su % p) %= p;
		}
		for(int i = 1; i <= siz[v]; i++){
			for(int j = 0; j <= siz[u]; j++){
				(P[u][i + 1] += P[v][i] * i % p * ksm(j, p - 2, p) % p * sp[u][j] % p);
				(E[u][i + 1] += (sum - sE[v] + E[v][i] + siz[u] - siz[v] - 1) % p * P[v][i] * i % p * ksm(j, p - 2, p) % p * sp[u][j] % p) %= p;
			}
		}
		for(int i = siz[u]; i >= 0; i--){
			for(int j = 1; j <= siz[v]; j++){
				(sp[u][i + j] += sp[u][i] * P[v][j] % p) %= p;
			}
//			(P[u][i + 1] += P[v][i] * i % p * su % p) %= p;
		}
	}
//	Son(G, u){
//		if(v == F) continue;
//		for(int i = 1; i < n; i++){
//		}
//	}
	for(int i = 1; i <= n; i++) (sE[u] += E[u][i]) %= p;
}
//bool __end__;
signed main(){
//	printf("%lldMB\n", (&__begin__ - &__end__) >> 20);
//	freopen("recollector1.in", "r", stdin);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	read(c), read(T);
	while(T--){
		G.clear(n);
		for(int i = 1; i <= n; i++){
			sE[i] = 0;
			for(int j = 1; j <= n; j++){
				P[i][j] = E[i][j] = sp[i][j] = 0;
			}
		}
		read(n);
		for(int i = 1, u, v; i < n; i++){
			read(u), read(v);
			G.add(u, v), G.add(v, u);
		}
		dfs(1, 0);
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= n; j++){
				if(P[i][j]){
					print(i), Kg, print(j), Kg, print(P[i][j] * 60 % p), puts("/60");
					print(E[i][j] * 60 % p), puts("/60");
				}
			}
		}
		print(sE[1]), Ed;
	}
/*
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
	return 0;
}

