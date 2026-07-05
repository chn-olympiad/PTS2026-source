#include<bits/stdc++.h>
using namespace std;
#define N 100050
int n, m, i, j, k, x, y, o, o2, P, dfsn, lc[N], rc[N], sum[N], len[N], dfs_[N], a[N], b[N], p[N*2], r[N], fa[N], l, v[N*2], h[N*2], R[N], Rank[N*2], rrank[N*2];
vector<int> sr[N], to[N];
struct B{
	int l, r, q;
} d[N*2];
void cun(int a, int b) {
	d[++l].l = a, d[l].r = b, d[l].q = r[a], r[a] = l;
}
void init_dfs(int k, int last) {
	int i, y;
	v[k] = h[k] = 1;
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		fa[y] = k, init_dfs(y, k), h[k] = max(h[k], h[y]+1), v[k] += v[y];
	}
}
void init_dfs2(int k, int last) {
	int i, y, s=0, s2=0;
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		if (h[y] > s) s2 = s, s = h[y];
		else if (h[y] > s2) s2 = h[y];
	} 
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		v[y+n] = v[k+n]+v[k]-v[y];
		h[y+n] = max(h[y]==s?s2:s, h[k+n])+1;
		init_dfs2(y, k);
	}
}
void init_dfsn(int k, int last) {
	int i, y;
	lc[k] = dfs_[k] = ++dfsn;
	to[h[k]].push_back(k);
	for (i=r[k]; i; i=d[i].q) {
		y = d[i].r;
		if (y == last) continue;
		init_dfsn(y, k);
	}
	rc[k] = dfsn;
}
int find(int x, int y) {//求x为根，询问y时的答案
	if (h[x] < h[y]) {
		int k, l=0, r=len[h[y]]-1, mid;
		while (l < r) {
			mid = l+r>>1;
			k = to[h[y]][mid];
			if (lc[k] <= x && x <= rc[k]) break;
			else if (rc[k] < x) l = mid+1;
			else r = mid-1;
		}
		return h[x]-h[y]+1+v[1]-sum[h[y]]+rrank[y]-(rrank[y]>rrank[l]?1:0);
	}
	else return v[1]-sum[h[y]]+rrank[y];
}
struct Tree {
	vector<int> w;
	map<int, int> f;
	set<int> s;
} t[N*2];
bool cmp(int x, int y) {
	return h[x] < h[y];
}
int nr, nr2;
void go_tree(int now) {
	int k;
	while(t[now].s.size()) {
		k = *t[now].s.begin(), t[now].s.erase(k);
		go_tree(t[now].f[k]);
	}
	int s = nr, s2 = nr2;
	for (int i : t[now].w) {
		if (i <= n) nr2++, sr[h[i]].push_back(i), len[h[i]]++, sum[h[i]] += v[i];
		Rank[i] = s, nr++;
		rrank[i] = s2;
	}
}
void init() {
	int i, j, k, y, now;
	init_dfs(1, 0);//求出父亲，子树高和子树大小 
	init_dfs2(1, 0);//求出反子树高和反子树大小 
	init_dfsn(1, 0);//求出dfs序 
	for (i=1; i<=n*2; i++) p[i] = i;
	sort(p+1, p+n*2+1, cmp);
	for (i=2; i<=n*2; i++) {//从二开始，因为根节点反树高为 0 
		k = p[i];
		if (!R[h[k]]) {
			R[h[k]] = ++P;
			now = R[h[p[i-1]]];
			if (now) nr2 = nr = 1, go_tree(now);
		}
		a[0] = 0;
		if (k > n) {
			k -= n;
			for (j=r[fa[k]]; j; j=d[j].q) {
				y = d[j].r;
				if (y == k) continue;
				a[++a[0]] = Rank[y];
			}
			k += n;
		} 
		else {
			for (j=r[k]; j; j=d[j].q) {
				y = d[j].r;
				if (y == fa[k]) continue;
				a[++a[0]] = Rank[y];
			}
		}
		sort(a+1, a+a[0]+1);
		now = R[h[k]];
		for (j=1; j<=a[0]; j++) {
			if (t[now].f[a[j]]) now = t[now].f[a[j]];
			else t[now].s.insert(a[j]), t[now].f[a[j]] = ++P, now = P;
		}
		t[now].w.push_back(k);
	}
	now = R[h[p[n*2]]];
	if (now) nr2 = nr = 1, go_tree(now);
}
int main() {
	scanf("%*d%d", &n);
	for (i=1; i<n; i++) scanf("%d%d", &x, &y), cun(x, y), cun(y, x);
	init();
	for (i=1; i<=n; i++) printf("%d\n", sum[i]);
	scanf("%d", &m);
	for (i=1; i<=m; i++) {
		scanf("%d%d%d%d%d", &x, &y, &o, &o2, &k);
		if (!o && !o2) printf("%d\n", find(x, y));
		else if (o && !o2) {
			
		}
		else if (!o2 && o) {
			
		}
		else {
			//不会 
		}
	}
	return 0;
}

