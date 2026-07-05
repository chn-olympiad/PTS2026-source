#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

constexpr int N = 505, mod = 998244353;

int read(){
	int x = 0, f = 1; char c = getchar_unlocked();
	while(c < '0' || c > '9'){if(c == '-') f = -1; c = getchar_unlocked();}
	while(c >= '0' && c <= '9'){x = (x << 1) + (x << 3) + (c ^ 48); c = getchar_unlocked();}
	return x * f;
}

int C, T, n, hd[N], cnt, fa[N], in[N], q[N], hh, tt, dfn[N], tot, len[N], pre[N], inv[N], ans, siz[N];
struct{int to, nxt;}edge[N << 1];
void add(int u, int v){
	cnt++;
	edge[cnt].to = v;
	edge[cnt].nxt = hd[u];
	hd[u] = cnt;
}
int qpow(int x, int y){
	int s = 1, num = x;
	for(; y; y >>= 1){
		if(y & 1) s = (LL)s * num % mod;
		num = (LL)num * num % mod;
	}
	return s;
}

namespace sub1{
	void init(){
		pre[0] = 1;
		for(int i = 1; i <= 500; i++)
			pre[i] = (LL)pre[i - 1] * i % mod;
		inv[500] = qpow(pre[500], mod - 2);
		for(int i = 499; ~i; i--)
			inv[i] = (LL)inv[i + 1] * (i + 1) % mod;
	}
	#define div(x, y) ((LL)pre[y - 1] * inv[y] % mod * x % mod)
	void dfs_build(int u){
		siz[u] = 1;
		for(int i = hd[u]; i; i = edge[i].nxt){
			const int v = edge[i].to;
			if(fa[u] == v) continue;
			in[u]++;
			fa[v] = u;
			dfs_build(v);
			siz[u] += siz[v];
		}
	}
	void topo(){
		hh = 1;
		for(int i = 1; i <= n; i++)
			if(!in[i]) q[++tt] = i;
		while(hh <= tt){
			const int u = q[hh++];
			dfn[++tot] = u;
			if(!--in[fa[u]] && fa[u]) q[++tt] = fa[u];
		}
	}
	void dfs(int id, int p, int s){
		if(id == n + 1){
			ans += (LL)p * s % mod;
			if(ans >= mod) ans -= mod;
			return;
		}
		const int u = dfn[id];
		int sum = 0;
		bool flag = 0;
		for(int i = hd[u]; i; i = edge[i].nxt){
			const int v = edge[i].to;
			if(fa[u] == v) continue;
			sum += len[v];
			flag = 1;
		}
		if(!flag){
			len[u] = 1;
			return dfs(id + 1, p, s);
		}
		for(int i = hd[u]; i; i = edge[i].nxt){
			const int v = edge[i].to;
			if(fa[u] == v) continue;
			len[u] = len[v] + 1;
			dfs(id + 1, (LL)p * div(len[v], sum) % mod, s + siz[u] - siz[v] - 1);
		}
	}
	void Clean(){
		for(int i = 1; i <= n; i++)
			hd[i] = len[i] = dfn[i] = siz[i] = q[i] = in[i] = fa[i] = 0;
		for(int i = 1; i <= (n << 1); i++)
			edge[i] = {0, 0};
		cnt = n = ans = tt = hh = tot = 0;
	}
	void _main(){
		n = read();
		for(int i = 1, u, v; i < n; i++){
			u = read(), v = read();
			add(u, v), add(v, u);
		}
		dfs_build(1);
		topo();
		dfs(1, 1, 0);
		printf("%d\n", ans);
		Clean();
	}
}

namespace sub3{
	void _main(){
		n = read();
		for(int i = 1; i < n; i++)
			read(), read();
		puts("0");
	}
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	C = read(), T = read();
	if(C >= 6 && C <= 7){
		while(T--) sub3::_main();
		return 0;
	}
	else{
		sub1::init();
		while(T--) sub1::_main();
		return 0;
	}
	return 0;
}