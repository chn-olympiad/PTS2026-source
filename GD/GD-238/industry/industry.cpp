#include <bits/stdc++.h>
using namespace std;

const int MXN = 1e5;

int c, n, m;
long long ns;
vector< int > g[MXN];
struct node{
	vector< node > s;
}a[MXN];
struct id{
	node x;
	int ip;
}tmp[MXN];
int fa[2000][2000], f[2000][2000], tpx, x[MXN], tpy, y[MXN], dep[MXN], st[MXN][17];

int read(){
	int x = 0;
	char c = getchar();
	for(;c < '0' || c > '9';) c = getchar();
	for(;c >= '0' && c <= '9';c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return x;
}

int comp(node x, node y){
	int i;
	for(i = 0;i < (int)min(x.s.size(), y.s.size());++i){
		int res = comp(x.s[i], y.s[i]);
		if(res) return res;
	}
	return i < (int)x.s.size() ? 1 : i < (int)y.s.size() ? -1 : 0;
}

bool cmp(node x, node y){
	return comp(x, y) == 1;
}

bool cmpid(id x, id y){
	return cmp(x.x, y.x);
}

void dfs(int u, int father, int rt){
	fa[rt][u] = father;
	a[u].s.clear();
	for(auto v : g[u]){
		if(v == father) continue;
		dfs(v, u, rt);
		a[u].s.push_back(a[v]);
		for(auto x : a[v].s) a[u].s.push_back(x);
	}
	if(a[u].s.size()) sort(a[u].s.begin(), a[u].s.end(), cmp);
}

void pre(int u, int fa){
	int i;
	st[u][0] = fa;
	for(i = 1;(1 << i) <= dep[u];++i) st[u][i] = st[st[u][i - 1]][i - 1];
	for(auto v : g[u]){
		if(v == fa) continue;
		dep[v] = dep[u] + 1;
		pre(v, u);
	}
}

int LCA(int x, int y){
	int i;
	if(dep[x] < dep[y]) swap(x, y);
	int dst = dep[x] - dep[y];
	for(i = 0;(1 << i) <= dst;++i)
		if(dst >> i & 1) x = st[x][i];
	if(x == y) return x;
	for(i = log2(dep[x]);i >= 0;--i)
		if(st[x][i] != st[y][i]){
			x = st[x][i];
			y = st[y][i];
		}
	return st[x][0];
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int i, j, l, r;
	c = read();
	n = read();
	for(i = 1;i < n;++i){
		int u = read() - 1, v = read() - 1;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c == 1){
		int rt = 0;
		for(i = 0;i < n;++i)
			if((int)g[i].size() == n - 1) rt = i;
		for(m = read();m;--m){
			int s = read() - 1, t = read() - 1, ox = read(), oy = read(), r = read();
			tpx = tpy = 0;
			if(ox){
				if(s == t) x[tpx++] = s;
				else if(s == rt || t == rt){
					x[tpx++] = s;
					x[tpx++] = t;
				}
				else{
					x[tpx++] = s;
					x[tpx++] = rt;
					x[tpx++] = t;
				}
			}
			else x[tpx++] = s;
			if(oy){
				if(s == t) y[tpy++] = s;
				else if(s == rt || t == rt){
					y[tpy++] = s;
					y[tpy++] = t;
				}
				else{
					y[tpy++] = s;
					y[tpy++] = rt;
					y[tpy++] = t;
				}
			}
			else y[tpy++] = t;
			ns = 0;
			for(i = 0;i < tpx;++i)
				for(j = 0;j < tpy;++j)
					if(x[i] == rt)
						if(y[j] == rt){
							if(1 <= r) ++ns;
						}
						else{
							if(2 <= r) ++ns;
						}
					else
						if(y[j] == x[i]){
							if(1 <= r) ++ns;
						}
						else if(y[j] == rt){
							if(2 <= r) ++ns;
						}
						else{
							if(3 <= r) ++ns;
						}
			printf("%lld\n", ns);
		}
		return 0;
	}
	if(c == 2){
		pre(0, -1);
		for(m = read();m;--m){
			int s = read() - 1, t = read() - 1, ox = read(), oy = read(), r = read();
			ns = 0;
			if(ox && oy){
				int lca = LCA(s, t);
				ns += dep[s] + dep[t] - (dep[lca] << 1) + 1;
			}
			else if(ox || oy) ++ns;
			else if(s == t) ++ns;
			printf("%lld\n", ns);
		}
		return 0;
	}
	for(i = 0;i < n;++i){
		dfs(i, -1, i);
		for(j = 0;j < n;++j) tmp[j] = {a[j], j};
		sort(tmp, tmp + n, cmpid);
		for(l = 0;l < n;l = r){
			for(r = l + 1;r < n && comp(tmp[l].x, tmp[r].x) == 0;) ++r;
			for(j = l;j < r;++j) f[i][tmp[j].ip] = 1 + l;
		}
	}
//	for(i = 0;i < n;++i){
//		for(j = 0;j < n;++j) printf("%d ", f[i][j]);
//		putchar('\n');
//	}
	for(m = read();m;--m){
		int s = read() - 1, t = read() - 1, ox = read(), oy = read(), r = read();
		tpx = tpy = 0;
		if(ox){
			for(i = t;i != s;i = fa[s][i]) x[tpx++] = i;
			x[tpx++] = s;
		}
		else x[tpx++] = s;
		if(oy){
			for(i = t;i != s;i = fa[s][i]) y[tpy++] = i;
			y[tpy++] = s;
		}
		else y[tpy++] = t;
		ns = 0;
		for(i = 0;i < tpx;++i)
			for(j = 0;j < tpy;++j)
				if(f[x[i]][y[j]] <= r) ++ns;
		printf("%lld\n", ns);
	}
	return 0;
}
