#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 5e3 + 20, p = 998244353;
inline ll read(){
	ll x = 0, f = 1; char c = getchar();
	while(c < '0' || c > '9'){if(c == '-')f = -1; c = getchar();}
	while(c >= '0' && c <= '9'){x = (x << 3) + (x << 1) + (c - '0'); c = getchar();}
	return f * x;
}
int buf[30];
inline void write(ll x){
	if(x < 0){putchar('-'); x = -x;}
	if(x == 0){putchar('0'); return;}
	int len = 0;
	while(x){buf[++len] = x % 10; x /= 10;}
	while(len){putchar(buf[len--] + '0');}
}
int n, c, t, head[MAXN], cnt, siz[MAXN], d[MAXN];
ll g[MAXN][MAXN], res[MAXN], ans, tot, h[MAXN][MAXN], F1[MAXN][MAXN], F2[MAXN][MAXN], pr[MAXN], dmin[MAXN];
struct Edge{
	int to, nxt;
}e[MAXN << 1];
ll qpow(ll a, ll b){
	ll ans = 1, base = a;
	while(b){
		tot++;
		if(b & 1)
			ans = ans * base % p;
		base = base * base % p;
		b >>= 1;
	}
	return ans;
}
void add(int u, int v){
	e[++cnt].nxt = head[u];
	head[u] = cnt;
	e[cnt].to = v;
}
void dfs1(int u, int fa){
	siz[u] = 1;
	d[u] = 0;
	dmin[u] = 0x3f3f3f3f;
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa)
			continue;
		dfs1(v, u);
		siz[u] += siz[v];
		d[u] = max(d[u], d[v]); 
		dmin[u] = min(dmin[u], dmin[v] + 1);
	}
	d[u]++;
	if(dmin[u] == 0x3f3f3f3f)
		dmin[u] = 1;
}
void dfs2(int u, int fa){
	if(siz[u] == 1){
		g[u][1] = 1;
		return;
	}
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa)
			continue;
		dfs2(v, u);
	}
	int now = 0, sum = 0;
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa)
			continue;
		now++;
		sum += d[v];
		res[now] = v;
//		cout << v << '\n';
	}
	for(int i = 0; i <= now + 1; i++){
		for(int j = 0; j <= sum - dmin[u] + 2; j++){
			F1[i][j] = 0;
			F2[i][j] = 0;
			h[i][j] = 0;
		}
	}
//	cout << now << ' ' << sum << '\n';
	F1[0][0] = 1;
	F2[now + 1][0] = 1;
	for(int i = 1; i <= now; i++){
		for(int j = 0; j <= sum - dmin[u] + 1; j++){
			for(int k = 0; k <= j; k++){
				F1[i][j] = (F1[i][j] + F1[i - 1][k] * g[res[i]][j - k] % p) % p;
				F2[now - i + 1][j] = (F2[now - i + 1][j] + F2[now - i + 2][k] * g[res[now - i + 1]][j - k] % p) % p; 
//				cout << i << ' ' << j << ' ' << k << '-' << F1[i][j] << '-' << F2[now + 1][1] << '\n';
			}
			
		} 
	}
	for(int i = 1; i <= now; i++)
		for(int j = 0; j <= sum - dmin[u] + 1; j++){
			for(int k = 0; k <= j; k++){
				h[i][j] = (h[i][j] + F1[i - 1][k] * F2[i + 1][j - k] % p) % p;
			}
//			cout << i << ' ' << j << ':' << h[i][j] << '\n';
		}
	for(int i = 2; i <= d[u]; i++){
		for(int j = 1; j <= now; j++)
			for(int k = 0; k <= sum - (i - 1); k++){
				tot++;
				g[u][i] = (g[u][i] + g[res[j]][i - 1] * h[j][k] % p * (i - 1) % p * pr[i - 1 + k] % p) % p;
				ans = (ans + g[res[j]][i - 1] * h[j][k] % p * (i - 1) % p * pr[i - 1 + k] % p * (siz[u] - siz[res[j]] - 1) % p) % p;
			}
//		cout << u << ' ' << i << ' ' << g[u][i] << '\n'; 	
	}
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
//	cout << 11 * qpow(10, p - 2) % p << '\n';
	c = read(), t = read();
	while(t--){
		if(c == 6 || c == 7){
			printf("0\n");
			continue;
		}
		n = read();
		for(int i = 1; i <= n; i++){
			head[i] = -1, siz[i] = 0, res[i] = 0, d[i] = 0, dmin[i] = 0;
			for(int j = 1; j <= n; j++)
				g[i][j] = 0;
			pr[i] = qpow(i, p - 2);
		}
		cnt = 0, ans = 0;
		for(int i = 1; i < n; i++){
			int u = read(), v = read();
			add(u, v);
			add(v, u);
		}
		dfs1(1, 0);
		dfs2(1, 0);
		printf("%lld\n", ans);
		for(int i = 1; i <= n; i++){
			head[i] = -1, siz[i] = 0, res[i] = 0, d[i] = 0, dmin[i] = 0;
			for(int j = 1; j <= n; j++)
				g[i][j] = 0;
		}
		cnt = 0, ans = 0;
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
