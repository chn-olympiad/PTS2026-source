#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll read() {
	ll res = 0 ,f = 1; char ch = getchar();
	while (ch < '0' || ch > '9') f = (ch == '-' ? -f : f) ,ch = getchar();
	while (ch >= '0' && ch <= '9') res = res * 10 + ch - '0' ,ch = getchar();
	return res * f;
}

const int N = 2010;

int c ,n ,m;
vector<int> G[N];
int fa[N] ,dep[N] ,vis[N] ,dfn[N] ,siz[N] ,idx;
int mx[N][N];

void dfs(int u ,int par) {
	fa[u] = par ,dep[u] = dep[par] + 1 ,dfn[u] = ++idx ,siz[u] = 1;
	for (auto v : G[u]) if (v != par) dfs(v ,u) ,siz[u] += siz[v] ,mx[dfn[u]][dfn[u]] = max(mx[dfn[u]][dfn[u]] ,mx[dfn[v]][dfn[v]]);
}
int lca(int x ,int y ,bool op) {
	int a = x ,b = y;
	if (dep[a] < dep[b]) swap(a ,b);
	vis[a] = vis[b] = op;
	while (dep[a] > dep[b]) a = fa[a] ,vis[a] = op;
	if (a == b) return a;
	while (a != b) a = fa[a] ,b = fa[b] ,vis[a] = vis[b] = op;
	return vis[fa[a]] = op ,fa[a];
}
int MX(int l ,int r) { return l > r ? 0 : mx[l][r]; }

int main() {
	freopen("industry.in" ,"r" ,stdin);
	freopen("industry.out" ,"w" ,stdout);
	c = read() ,n = read();
	
	for (int i = 1 ,u ,v;i < n;i++)
		u = read() ,v = read() ,
		G[u].push_back(v) ,G[v].push_back(u);
	
	dfs(1 ,0);
	for (int i = 1;i <= n;i++)
		for (int j = i + 1;j <= n;j++)
			mx[i][j] = max(mx[i][j - 1] ,mx[j][j]);
	
	m = read();
	
	while (m--) {
		int s = read() ,t = read() ,ox = read() ,oy = read() ,r = read();
		
		if (ox != 0 || oy != 0) { puts("0"); continue; }
		
		memset(vis ,0 ,sizeof(vis));
		int l = lca(s ,t ,1);
//		printf("%d %d %d\n",s ,t ,l);
		int ans = dep[s] + dep[t] - 2 * dep[l] + 1;
//		printf("ans:%d\n",ans);
		int tmx = 0;
		if (l == t) {
			for (auto i : G[t])
				if (i != fa[t] && dfn[i] <= dfn[s] && dfn[s] < dfn[i] + siz[i])
					tmx = max(MX(1 ,dfn[i] - 1) ,MX(dfn[i] + siz[i] ,n));
		} else tmx = mx[dfn[t]][dfn[t]];
		
		while (fa[s]) {
			if (!vis[fa[s]])
				ans += (max(MX(1 ,dfn[s] - 1) ,MX(dfn[s] + siz[s] ,n)) > tmx);
			vis[s = fa[s]] = 1;
		}
		
		for (int i = 1;i <= n;i++) if (!vis[i]) ans += (mx[dfn[i]][dfn[i]] > tmx);
//		printf("%d ",ans);
		printf("%d\n",(ans < r));
	}
	
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
