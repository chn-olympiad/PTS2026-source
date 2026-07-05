#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
const int N = 1e5 + 10, M = 18;
inline ll read(){
	ll x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')
		  f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
int c, n, m;
vector<int> E[N];
inline void add(int u, int v){
	E[u].push_back(v);
	E[v].push_back(u);
}
namespace Sub1{
	int rt;
	inline vector<int> getpath(int u, int v){
		if(u == v)
		  return {u};
		if(u != rt && v != rt)
		  return {u, rt, v};
		return {u, v};
	}
	inline int f(int x, int y){
		if(x == y)
		  return 1;
		if(x != rt){
			if(y == rt)
			  return 2;
			return 3;
		}
		return 2;
	}
	inline void solve(){
		for(int i = 1; i <= n; ++i)
		  if((int)E[i].size() == n - 1)
		    rt = i;
		m = read();
		while(m--){
			int ans = 0;
			int s = read(), t = read(), ox = read(), oy = read(), r = read();
			vector<int> X, Y;
			if(!ox)
			  X.push_back(s);
			else
			  X = getpath(s, t);
			if(!oy)
			  Y.push_back(t);
			else
			  Y = getpath(s, t);
			for(auto a : X)
			  for(auto b : Y)
			    ans += (f(a, b) <= r);
			write(ans);
			putchar('\n');
		}
	}
}
int cnt;
int rt[N], fa[N], id[N], dfn[N], top[N], dep[N], son[N], siz[N];
int Fa[M][N];
inline int LCA(int u, int v){
	while(top[u] != top[v]){
		if(dep[top[u]] < dep[top[v]])
			swap(u, v);
		u = fa[top[u]];
	}
	return dep[u] < dep[v] ? u : v;
}
inline int getdis(int u, int v){
	return dep[u] + dep[v] - 2 * dep[LCA(u, v)];
}
namespace Sub2{
	inline void solve(){
		m = read();
		while(m--){
			int ans = 0;
			int s = read(), t = read(), ox = read(), oy = read(), r = read();
			assert(r == 1);
			if(!ox && !oy)
			  ans = (s == t);
			else if(!ox && oy)
			  ans = 1;
			else if(ox && !oy)
			  ans = 1;
			else
			  ans = getdis(s, t) + 1;
			write(ans);
			putchar('\n');
		}
	}
}
inline void dfs1(int u, int f){
	for(int i = 1; i < M; ++i)
		Fa[i][u] = Fa[i - 1][Fa[i - 1][u]];
	siz[u] = 1;
	for(auto v : E[u]){
		if(v == f)
			continue;
		Fa[v][0] = fa[v] = u;
		dep[v] = dep[u] + 1;
		dfs1(v, u);
		siz[u] += siz[v];
		if(siz[v] > siz[son[u]])
			son[u] = v;
	}
}
inline void dfs2(int u, int k){
	top[u] = k;
	dfn[u] = ++cnt;
	id[cnt] = u;
	if(!son[u])
		return ;
	dfs2(son[u], k);
	for(auto v : E[u]){
		if(v == fa[u] || v == son[u])
			continue;
		dfs2(v, v);
	}
}
inline int getk(int u, int k){
	for(int i = M - 1; i >= 0; --i)
		if((k >> i) & 1)
			u = Fa[u][i];
	return u;
}
namespace Seg{
	int cnt;
	struct Node{
		int lson, rson;
		int sum;
	}X[N << 5];
	inline void update(int &k, int l, int r, int i){
		X[++cnt] = X[k];
		k = cnt;
		++X[k].sum;
		if(l == i && i == r)
			return ;
		int mid = (l + r) >> 1;
		if(i <= mid)
			update(X[k].lson, l, mid, i);
		else
			update(X[k].rson, mid + 1, r, i);
	}
	inline int query(int k1, int k2, int l, int r, int ql, int qr){
		if(ql > qr)
			return 0;
		if(l == ql && qr == r)
			return X[k1].sum - X[k2].sum;
		int mid = (l + r) >> 1;
		if(qr <= mid)
			return query(X[k1].lson, X[k2].lson, l, mid, ql, qr);
		else if(ql > mid)
			return query(X[k1].rson, X[k2].rson, mid + 1, r, ql, qr);
		else
			return query(X[k1].lson, X[k2].lson, l, mid, ql, mid) + query(X[k1].rson, X[k2].rson, mid + 1, r, mid + 1, qr);
	}
	inline int ask(int l, int r, int x){
		return query(rt[r], rt[l - 1], 1, n, x + 1, n);
	}
};
inline int f(int u, int v){
	int k = LCA(u, v);
	if(k == v){
//		cerr << "op1 ";
		int kk = getk(u, dep[u] - dep[v] - 1);
//		cerr << kk << ' ' << dfn[kk] << ' ' << dfn[kk] + siz[kk] - 1 << '\n';
		int rk = Seg::ask(dfn[kk], dfn[kk] + siz[kk] - 1, n - siz[kk]) + 1;
		int x = u;
		while(x != v){
			rk -= (siz[x] > n - siz[kk]);
			++rk;
			x = fa[x];
		}
//		cerr << rk << '\n';
		return rk;
	}
	else{
//		cerr << "op2 ";
		int rk = Seg::ask(1, n, siz[v]) + 1;
		int x = u, lst = 0;
		while(x){
			rk -= (siz[x] > siz[v]);
			if(dep[x] >= dep[k])
				++rk;
			else
				rk += (n - siz[lst] > siz[v]);
			lst = x;
			x = fa[x];
		}
		return rk;
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	c = read(), n = read();
	for(int u, v, i = 1; i < n; ++i){
		u = read(), v = read();
		add(u, v);
	}
	if(c == 1)
	  Sub1::solve();
	else{
		dfs1(1, 1);
		dfs2(1, 1);
		if(c == 2)
		  Sub2::solve();
		else{
			for(int i = 1; i <= n; ++i){
				rt[i] = rt[i - 1];
				Seg::update(rt[i], 1, n, siz[id[i]]);
			}
			m = read();
			while(m--){
				int s = read(), t = read(), ox = read(), oy = read(), r = read();
				if(!ox && !oy){
					write(f(s, t) <= r);
					putchar('\n');
					continue;
				}
			}
		}
	}
	return 0;
}