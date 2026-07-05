#include <bits/stdc++.h>
using namespace std;
#define pb	push_back
const int mxn = 1e5+10;
int Sub, n, m, hd[mxn], e[mxn << 1][2], deg[mxn], fa[mxn], dep[mxn], Fa[mxn][19];
int dfx = 0, dfn[mxn], lg[mxn], st[19][mxn];
struct A{
	int u, v, ou, ov, r;
} q[mxn];
void dfs1(int u){
	dfn[u] = ++dfx;
	st[0][dfx] = fa[u];
	int i, v;
	for(i = 1, Fa[u][0] = fa[u]; i <= 18; i++) Fa[u][i] = Fa[Fa[u][i - 1]][i - 1];
	for(i = hd[u]; i > 0; i = e[i][0]){
		v = e[i][1];
		if(v != fa[u]){
			fa[v] = u; dep[v] = dep[u] + 1; dfs1(v);
		}
	}
}
inline int Mx(int u, int v){return dep[u]<dep[v]?u:v;}
int lca(int u, int v){
	if(u == v) return u;
	int l = dfn[u], r = dfn[v];
	if(l > r) swap(l, r);
	int i = lg[r - l];
	return Mx(st[i][l + 1], st[i][r - (1 << i) + 1]);
}
int getfa(int u, int x){
	for(int i = 0; x > 0; i++, x >>= 1){
		if(x & 1) u = Fa[u][i];
	}
	return u;
}
namespace Sub1{
	int rt, a[mxn], b[mxn];
	bool chk(int u, int v, int r){
		int x;
		if(u == rt){
			if(v == rt) x = 1;
			else x = 2;
		}else{
			if(v == u) x = 1;
			else if(v == rt) x = 2;
			else x = 3;
		}
		return x <= r;
	}
	bool solve(){
		int i, j, p, u, v, l1, l2, ans;
		for(i = 1; i <= n; i++){
			if(deg[i] >= n - 1) break;
		}
		if(i > n) return false;
		rt = i;
		for(i = 1; i <= m; i++){
			ans = 0;
			u = q[i].u; v = q[i].v;
			if(!q[i].ou || u == v){
				l1 = 1; a[1] = u;
			}else if(u == rt || v == rt){
				l1 = 2; a[1] = rt; a[2] = u + v - rt;
			}else{
				l1 = 3; a[1] = u; a[2] = v; a[3] = rt;
			}
			if(!q[i].ov || u == v){
				l2 = 1; b[1] = v;
			}else if(u == rt || v == rt){
				l2 = 2; b[1] = rt; b[2] = u + v - rt;
			}else{
				l2 = 3; b[1] = u; b[2] = v; b[3] = rt;
			}
			for(j = 1; j <= l1; j++){
				for(p = 1; p <= l2; p++){
					if(chk(a[j], b[p], q[i].r)) ans++;
				}
			}
			printf("%d\n", ans);
		}
		return true;
	}
}
namespace Sub2{
	bool solve(){
		int i, u, v;
		for(i = 1; i <= m; i++){
			if(q[i].r != 1) return false;
		}
		for(i = 1; i <= m; i++){
			u = q[i].u; v = q[i].v;
			if(q[i].ou && q[i].ov){
				printf("%d\n", dep[u] + dep[v] - (dep[lca(u, v)] << 1) + 1);
			}else if(q[i].ou || q[i].ov || u == v){
				printf("1\n");
			}else{
				printf("0\n");
			}
		}
		return true;
	}
}
namespace Sub3{
	int U, V, rt = 0, dis[mxn], disu[mxn], disv[mxn], fa2[mxn], fau[mxn], fav[mxn];
	int k = 0, rk[mxn];
	vector<int> f[mxn], a[mxn], E[mxn];
	void dfs2(int u){
		int i, v;
		for(i = hd[u]; i > 0; i = e[i][0]){
			v = e[i][1];
			if(v != fa2[u]){
				fa2[v] = u; dis[v] = dis[u] + 1; dfs2(v);
			}
		}
	}
	void dfs3(int u){
		dis[u] = 0;
		int i, v;
		for(i = hd[u]; i > 0; i = e[i][0]){
			v = e[i][1];
			if(v != fa2[u]){
				fa2[v] = u; dfs3(v);
				dis[u] = max(dis[u], dis[v] + 1);
				E[u].pb(v);
			}
		}
//		printf("dis %d %d\n", u, dis[u]);
		a[dis[u]].pb(u);
	}
	bool cmp(int u, int v){
		if(dis[u] != dis[v]) return dis[u] > dis[v];
		int i, r = min(E[u].size(), E[v].size());
		for(i = 0; i < r; i++){
			if(rk[E[u][i]] != rk[E[v][i]]){
				return rk[E[u][i]] > rk[E[v][i]];
			}
		}
		return E[u].size() > E[v].size();
	}
	bool cmp2(int u, int v){
		if(dis[u] != dis[v] || E[u].size() != E[v].size()) return false;
		int i, r = E[u].size();
		for(i = 0; i < r; i++){
			if(rk[E[u][i]] != rk[E[v][i]]) return false;
		}
		return true;
	}
	void solve2(){
		int i, j, u, v = 0;
		fa2[rt] = 0; dfs3(rt);
		for(i = 0; i < n && a[i].size(); i++){
			for(int u : a[i]){
				sort(E[u].begin(), E[u].end(), [&](const int x, const int y){ return rk[x] > rk[y]; });
			}
			sort(a[i].begin(), a[i].end(), cmp);
			for(j = a[i].size() - 1; ~j; j--){
				u = a[i][j];
				if(k > 0 && cmp2(u, v)) rk[u] = k;
				else rk[u] = ++k;
				v = u;
			}
		}
		for(i = 1; i <= n; i++){
//			printf("%d %d\n", i, rk[i]);
			if(rk[i] == k - 1) f[rt].pb(i);
		}
	}
	bool solve(){
		int i, u, v;
		vector<int>::iterator it;
		for(i = 1; i <= m; i++){
			if(q[i].r != 2 || q[i].ou || q[i].ov) return false;
		}
		fa2[1] = 0; dis[1] = 0; dfs2(1);
		for(i = 1, U = 1; i <= n; i++){
			if(dis[i] > dis[U]) U = i;
		}
		fa2[U] = 0; dis[U] = 0; dfs2(U);
		for(i = 1, V = 1; i <= n; i++){
			if(dis[i] > dis[V]) V = i;
			disu[i] = dis[i]; fau[i] = fa2[i];
		}
		fa2[V] = 0; dis[V] = 0; dfs2(V);
		for(i = 1; i <= n; i++){
			disv[i] = dis[i]; fav[i] = fa2[i];
		}
		for(i = 1; i <= n; i++){
			if(disu[i] < disv[i] || disu[i] + disv[i] > disu[V]){
				f[i].pb(fav[i]);
			}else if(disu[i] > disv[i]){
				f[i].pb(fau[i]);
			}else{
				rt = i;
			}
		}
		if(rt > 0){
			solve2();
		}
		for(i = 1; i <= m; i++){
			u = q[i].u; v = q[i].v;
			it = lower_bound(f[u].begin(), f[u].end(), v);
			if(v == u || (it != f[u].end() && *it == v)){
				printf("1\n");
			}else{
				printf("0\n");
			}
		}
		return true;
	}
}
namespace Sub4{
	bool chk(){
		int i;
		for(i = 1; i <= m; i++){
			if(q[i].ou && q[i].ov) return false;
		}
		return true;
	}
	int k = 0, ans, rk[mxn << 1], dis[mxn << 1];
	vector<int> E[mxn << 1], a[mxn];
	void dfs2(int u){
		dis[u] = dis[u + n] = 0;
		int i, v;
		for(i = hd[u]; i > 0; i = e[i][0]){
			v = e[i][1];
			if(v != fa[u]){
				dfs2(v);
				dis[u] = max(dis[u], dis[v] + 1);
				E[u].pb(v);
			}
		}
		a[dis[u]].pb(u);
	}
	void dfs3(int u){
		for(int v : E[u]){
			if(u != 1){
				dis[v + n] = dis[u + n] + 1;
				E[v + n].pb(u + n);
			}
			for(int w : E[u]){
				if(v != w){
					dis[v + n] = max(dis[v + n], dis[w] + 1);
					E[v + n].pb(w);
				}
			}
		}
		for(int v : E[u]){
			a[dis[v + n]].pb(v + n);
			dfs3(v);
		}
	}
	bool cmp(int u, int v){
		if(dis[u] != dis[v]) return dis[u] > dis[v];
		int i, r = min(E[u].size(), E[v].size());
		for(i = 0; i < r; i++){
			if(rk[E[u][i]] != rk[E[v][i]]){
				return rk[E[u][i]] > rk[E[v][i]];
			}
		}
		return E[u].size() > E[v].size();
	}
	bool cmp2(int u, int v){
		if(dis[u] != dis[v] || E[u].size() != E[v].size()) return false;
		int i, r = E[u].size();
		for(i = 0; i < r; i++){
			if(rk[E[u][i]] != rk[E[v][i]]) return false;
		}
		return true;
	}
	void dfs4(int u, int fa0, int x){
		int i, v;
		for(i = hd[u]; i > 0; i = e[i][0]){
			v = e[i][1];
			if(v != fa0){
				if(fa[v] == u){
					if(rk[v] > x) ans++;
				}else{
					if(rk[u + n] > x) ans++;
				}
				dfs4(v, u, x);
			}
		}
	}
	int qry(int u, int v){
		if(u == v) return 1;
		ans = 1;
		int x;
		if(lca(u, v) == v){
			x = rk[getfa(u, dep[u] - dep[v] - 1) + n];
		}else{
			x = rk[v];
		}
		dfs4(u, 0, x);
//		printf("x = %d, ans = %d\n", x, ans);
		return ans + 1;
	}
	void solve(){
		int i, j, u, v = 0;
		dfs2(1);
		dfs3(1);
		for(i = 0; i < n && a[i].size(); i++){
			for(int u : a[i]){
				sort(E[u].begin(), E[u].end(), [&](const int x, const int y){ return rk[x] > rk[y]; });
			}
			sort(a[i].begin(), a[i].end(), cmp);
			for(j = a[i].size() - 1; ~j; j--){
				u = a[i][j];
				if(k > 0 && cmp2(u, v)) rk[u] = k;
				else rk[u] = ++k;
				v = u;
			}
		}
//		for(i = 1; i <= n << 1; i++){
//			printf("dis, rk: %d %d %d\n", i, dis[i], rk[i]);
//		}
		for(i = 1; i <= m; i++){
			if(qry(q[i].u, q[i].v) <= q[i].r){
				printf("1\n");
			}else{
				printf("0\n");
			}
		}
	}
}
void solve(){
	int i, j, u, v;
	scanf("%d%d", &Sub, &n);
	for(i = 1; i <= n; i++){
		hd[i] = 0; deg[i] = 0;
	}
	for(i = 1; i >> 1 < n - 1; i++){
		scanf("%d%d", &u, &v); deg[u]++; deg[v]++;
		e[i][0] = hd[u]; e[i][1] = v; hd[u] = i;
		i++;
		e[i][0] = hd[v]; e[i][1] = u; hd[v] = i;
	}
	scanf("%d", &m);
	for(i = 1; i <= m; i++){
		scanf("%d%d%d%d%d", &q[i].u, &q[i].v, &q[i].ou, &q[i].ov, &q[i].r);
	}
	if(Sub1::solve()){
		return;
	}
	fa[1] = 1; dep[1] = 0; dfs1(1);
	for(i = 1, lg[0] = -1; i <= n; i++) lg[i] = lg[i >> 1] + 1;
	for(i = 1; 1 << i <= n; i++){
		for(j = 1; j + (1 << i) - 1 <= n; j++){
			st[i][j] = Mx(st[i - 1][j], st[i - 1][j + (1 << i - 1)]);
		}
	}
	if(Sub2::solve()){
		return;
	}
	if(Sub3::solve()){
		return;
	}
	if(Sub4::chk()){
		Sub4::solve(); return;
	}
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int t = 1;
	while(t--) solve();
	return 0;
}
