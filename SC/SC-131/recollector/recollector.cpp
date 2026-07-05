#include<bits/stdc++.h>
//#undef STDIO
const int N = 5010, MOD = 998244353;
int c, t, n, fa[N], d[N];
std::vector<int> g[N];
int qp(int x, int y){
	int ans = 1;
	while(y){
		if(y & 1) ans = 1ll * ans * x % MOD;
		x = 1ll * x * x % MOD;
		y >>= 1;
	}
	return ans;
}
namespace bf{
	int h[N], sum[N], ans, a[N], l[N], cnt[N], p[N];
	void dfs(int u){
		for(int v : g[u]){
			if(v == fa[u]) continue;
			fa[v] = u;
			d[v] = d[u] + 1;
			dfs(v);
		}
	}
	void dfs1(int u){
		p[u] = 1;
		int s = 0;
		for(int v : g[u]){
			if(v == fa[u]) continue;
			if(v == h[u]) cnt[v] = cnt[u];
			else cnt[v] = cnt[u] + 1;
			dfs1(v);
			p[u] = 1ll * p[u] * p[v] % MOD;
			s += l[v];
		}
		if(s) p[u] = 1ll * p[u] * l[h[u]] % MOD * qp(s, MOD - 2) % MOD;
		l[u] = l[h[u]] + 1;
	}
	void dfs2(int i){
		if(i > n){
			dfs1(1);
			for(int i = 1; i <= n; i++){
				sum[i] += 1ll * p[1] * cnt[i] % MOD;
				sum[i] %= MOD;
//				printf("u = %d, h = %d, cnt = %d, l = %d, p = %d\n", i, h[i], cnt[i], l[i], p[i]);
			}
//			puts("====================");
			return;
		}
		if((int)g[i].size() == 1 && g[i][0] == fa[i]){
			dfs2(i + 1);
			return;
		}
		for(int v : g[i]){
			if(v == fa[i]) continue;
			h[i] = v;
			dfs2(i + 1);
		}
	}
	void solve(){
		memset(h, 0, sizeof h);
		memset(sum, 0, sizeof sum);
		memset(l, 0, sizeof l);
		memset(cnt, 0, sizeof cnt);
		memset(p, 0, sizeof p);
		d[1] = 1;
		dfs(1);
		dfs2(1);
		ans = 0;
		for(int i = 1; i <= n; i++){
			ans += sum[i];
			sum[i] = 0;
			ans %= MOD;
		}
		printf("%d\n", ans);
	}
}
int main(){
#ifndef STDIO
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
#endif
	scanf("%d%d", &c, &t);
	while(t--){
		scanf("%d", &n);
		bool flg = true;
		for(int i = 1; i <= n; i++){
			g[i].clear();
		}
		for(int i = 1; i < n; i++){
			int u, v;
			scanf("%d%d", &u, &v);
			if(u != i || v != i + 1) flg = false;
			g[u].emplace_back(v);
			g[v].emplace_back(u);
		}
		if(flg) printf("0\n");
		else bf::solve();
//		bf::solve();
	}
	fflush(stdout);
	fclose(stdin);
	fclose(stdout);
	return 0;
}