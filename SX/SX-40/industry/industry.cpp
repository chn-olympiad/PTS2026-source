#include<bits/stdc++.h>

using namespace std;

int n;
int fa[100010][20], d[100010], to[200010], nxt[200010], hd[200010], idx, ct[200010];

void add(int u, int v){ to[++ idx] = v; nxt[idx] = hd[u]; hd[u] = idx; }

void dfs(int u, int f){
	fa[u][0] = f; d[u] = d[f] + 1;
	for(int i = 1; i <= 17; i ++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for(int i = hd[u]; i; i = nxt[i]) if(to[i] != f){
		int v = to[i];
		dfs(v, u);
	}
}

int lca(int u, int v){
	if(d[u] < d[v]) swap(u, v);
	for(int i = 17; ~i; i --) if(d[fa[u][i]] >= d[v]) u = fa[u][i];
	if(u == v) return v;
	for(int i = 17; ~i; i --) if(fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
	return fa[u][0];
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c; scanf("%d", &c);
	scanf("%d", &n);
	for(int u, v, i = 1; i < n; i ++){
		scanf("%d%d", &u, &v);
		add(u, v), add(v, u);
		ct[u] ++, ct[v] ++;
	}
	if(c == 2){
		dfs(1, 0);
		int m; scanf("%d", &m);
		while(m --){
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(ox == 0 && oy == 0){
				puts("0");
			} else if(ox * oy == 0){
				puts("1");
			} else printf("%d \n", d[s] + d[t] - 2 * d[lca(s, t)] + 1);
		}
		return 0;
	} else if(c == 1){
		int rt = 1;
		for(int i = 1; i <= n; i ++) if(ct[i] == n - 1) { rt = i; break; }
		int m; scanf("%d", &m);
		while(m --){
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(ox == 0 && oy == 0){
				if(s == t) puts("1");
				else if(s == rt){
					if(r == 1){
						if(t == s) puts("1");
						else puts("0");
					} else puts("1");
				} else {
					if(r == 1){
						if(t == s) puts("1");
						else puts("0");
					}
					else if(t == rt){
						puts("1");
					} else {
						if(r == 2) puts("0");
						else puts("1");
					}
				}
			} else if(ox == 0 || oy == 0){
				if(s == t) puts("1");
				else if(s == rt){
					if(r == 1) puts("1");
					else puts("2");
				} else {
					if(t == rt){
						if(r == 1) puts("1");
						else puts("2");
					} else {
						if(r == 1) puts("1");
						else if(r == 2) puts("2");
						else puts("3");
					}
				}
			} else {
				if(s == t) puts("1");
				else if(s == rt){
					if(r == 1) puts("2");
					else puts("4");
				} else {
					if(t == rt){
						if(r == 1) puts("2");
						else puts("4");
					} else {
						if(r == 1) puts("3");
						else if(r == 2) puts("7");
						else puts("9");
					}
				}
			}
		}
	}
	return 0;
}
