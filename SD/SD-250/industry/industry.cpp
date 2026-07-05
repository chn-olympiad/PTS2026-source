#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
inline int read(){
	int x = 0; char c = getchar();
	while(c < '0' || c > '9') c = getchar();
	while(c >= '0' && c <= '9'){x = (x << 3) + (x << 1) + (c - '0'); c = getchar();}
	return x; 
}
int head[MAXN], cnt, d[MAXN], c, n, m, s, t, ox, oy, r, dep[MAXN], fa[MAXN], top[MAXN], Bigson[MAXN], siz[MAXN], ht[MAXN], res[MAXN];
vector <int> nxt[MAXN];
struct Edge{
	int to, nxt;
}e[MAXN << 1];
void add(int u, int v){
	e[++cnt].nxt = head[u];
	head[u] = cnt;
	e[cnt].to = v;
}
void dfs1(int u, int f){
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == f)
			continue;
		dfs1(v, u);
		siz[u] += siz[v];
		if(siz[v] > siz[Bigson[u]])
			Bigson[u] = v;
	}
}
void dfs2(int u, int h){
	top[u] = h;
	if(Bigson[u])
		dfs2(Bigson[u], h);
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == fa[u] || v == Bigson[u])	
			continue;
		dfs2(v, v);
	}	
}

int lca(int u, int v){
	while(top[u] != top[v]){
		if(dep[top[u]] < dep[top[v]])	
			swap(u, v);
		u = fa[top[u]];
	}
	return dep[u] < dep[v] ? u : v;
}
int check(int u, int v){
	if(ht[u] > ht[v])
		return 1;
	if(ht[u] < ht[v])
		return -1;
	for(int i = 0; i < min(nxt[u].size(), nxt[v].size()); i++){
		int now = check(nxt[u][i], nxt[v][i]);
		if(now != 0)
			return now;
	}
	if(nxt[u].size() > nxt[v].size())
		return 1;
	if(nxt[u].size() < nxt[v].size())
		return -1;
	return 0;
}
bool cmp(int u, int v){
	return check(u, v) > 0;
}
void dfs(int u, int f){
	ht[u] = 0;
	fa[u] = f;
	for(int i = head[u]; ~i; i = e[i].nxt){
		int v = e[i].to;
		if(v == f)
			continue;
		dfs(v, u);
		int L = 0, R = nxt[u].size() - 1;
		while(L < R){
			int mid = (L + R) >> 1;
			if(check(v, nxt[u][mid]) > 0)
				R = mid;
			else
				L = mid + 1;
		}
		nxt[u].push_back(0);
		for(int i = L; i < nxt[u].size() - 1; i++)
			nxt[u][i + 1] = nxt[u][i];
		nxt[u][L] = v;
		ht[u] = max(ht[v] + 1, ht[u]);
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	c = read();
	n = read();
	memset(head, -1, sizeof(head));
	for(int i = 1; i < n; i++){
		int u = read(), v = read();
		add(u, v);
		add(v, u);
		d[u]++;
		d[v]++;
	}
	dfs1(1, 0);
	dfs2(1, 1);
	m = read();
	while(m--){
		s = read(), t = read(), ox = read(), oy = read(), r = read();
		int ans = 0;
		if(s == t){
			printf("1\n");
			continue;
		}
			
		if(n == 2){
			if(ox == 0 && oy == 0)
				ans += (r >= 2);
			else if(ox == 1 && oy == 0 || ox == 0 && oy == 1)
				ans += 1 + (r >= 2);
			else
				ans += 2 + 2 * (r >= 2); 
			printf("%d\n", ans);
			continue;
		}
		if(c <= 1){
			if(ox == 0 && oy == 0){
				if(d[s] == 1 && d[t] == 1)
					ans += (r >= 3);
				else
					ans += (r >= 2);
			}
			else if(ox == 1 && oy == 0 || ox == 0 && oy == 1){
				if(d[s] == 1 && d[t] == 1)
					ans += 1 + (r >= 2) + (r >= 3);
				else
					ans += 1 + (r >= 2);
			}
			else{
				if(d[s] == 1 && d[t] == 1)
					ans += 3 + 4 * (r >= 2) + 2 * (r >= 3);
				else
					ans += 2 + 2 * (r >= 2);
			}
			printf("%d\n", ans);
			continue;
		}
		if(c == 2){
			int len = dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1;
//			cout << lca(s, t) << '\n';
			if(ox == 0 && oy == 0)
				ans = 0;
			else if(ox == 0 && oy == 1 || ox == 1 && oy == 0)
				ans = 1;
			else
				ans = len;
			printf("%d\n", ans);
			continue;
		}
		if(c >= 5 && c <= 8){
			for(int i = 1; i <= n; i++)
				nxt[i].clear();
			dfs(s, 0);
			for(int i = 1; i <= n; i++)
				res[i] = i;
			sort(res + 1, res + n + 1, cmp);
//			for(int i = 1; i <= n; i++)
//				cout << res[i] << '\n';
			int tot = 0, id = 0;
			for(int i = 1; i <= n; i++)
				if(res[i] == t){
					id = i;
					break;
				}
			for(int i = 1; i < id; i++)
				if(check(i, i + 1) == 0)
					tot++;
			if(id - tot <= r)
				printf("1\n");
			else
				printf("0\n");
		}
	}
	return 0;
}
