#include<bits/stdc++.h>
#define pb push_back
#define popcnt __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 1e5+5;
vint to[N], vec[N], son[N];
int a[N], dep[N], val[N], n, m, sum, Now;

namespace brute{

	void dfs(int u, int f){
		dep[u] = 0;
		for (int v: to[u]) if (v!=f) dfs(v, u), checkmax(dep[u], dep[v]);
		dep[u]++;
		vec[dep[u]].pb(u);
	}

	inline bool cmp(int x, int y){return son[x]<son[y];}

	inline void solve(){
		int u, v, _, r;
		for (int i = 1;i<n;i++) read(u, v), to[u].pb(v), to[v].pb(u);
		read(m);
		while (m--){
			read(u, v, _, _, r);
			for (int i = 1;i<=n;i++) vec[i].clear();
			dfs(u, 0); sum = Now = 0;
			for (int i = 1;i<=n;i++){
				for (int j: vec[i]){
					son[j].clear();
					for (int k: to[j]) if (dep[k]<dep[j]) son[j].pb(val[k]);
					sort(son[j].begin(), son[j].end(), greater<int>());
				}
				sort(vec[i].begin(), vec[i].end(), cmp);
				int lst = 0;
				for (int j: vec[i]){
					sum++;
					if (!lst || son[j]!=son[lst]) Now = sum;
					val[j] = Now, lst = j;
				}
			}
			for (int i = 1;i<=n;i++) r -= (val[i]>val[v]);
			printf("%d\n", r>=1);
		}
	}

}

namespace r1{

	const int M = 20;
	int fa[M][N];

	void dfs(int u, int f){
		dep[u] = dep[f]+1, fa[0][u] = f;
		for (int i = 1;i<M;i++) fa[i][u] = fa[i-1][fa[i-1][u]];
		for (int v: to[u]) if (v!=f) dfs(v, u);
	}

	int lca(int x, int y){
		if (dep[x]>dep[y]) swap(x, y); int d = dep[y]-dep[x];
		for (int i = 0;i<M;i++) if (d&(1<<i)) y = fa[i][y];
		if (x == y) return x;
		for (int i = M-1;i>=0;i--){
			if (fa[i][x]!=fa[i][y]) x = fa[i][x], y = fa[i][y];
		}
		return fa[0][x];
	}

	inline void solve(){
		int u, v, x, y, r;
		for (int i = 1;i<n;i++) read(u, v), to[u].pb(v), to[v].pb(u);
		dfs(1, 0);
		read(m);
		while (m--){
			read(u, v, x, y, r);
			if (x && y) printf("%d\n", dep[u]+dep[v]-2*dep[lca(u, v)]+1);
			else{
				if (x || y) printf("1\n");
				else printf("%d\n", u == v);
			}
		}
	}

}

namespace juhua{

	int d[N], x;

	inline vint Get(int a, int b){
		if (a == b) return {a};
		if (a == x || b == x) return {x, a+b-x};
		return {a, b, x};
	}

	inline int cal(int rt, int u){
		if (u == rt) return 1;
		if (rt == x) return 2;
		return 2+(u!=x);
	}

	inline void Set(int y){x = y;}

	inline void solve(){
		int u, v, x = 0, y, r, ans; vint vecu, vecv;
		for (int i = 1;i<n;i++) read(u, v), d[u]++, d[v]++;
		for (int i = 1;i<=n;i++) if (d[i]>d[x]) x = i;
		Set(x); read(m);
		while (m--){
			read(u, v, x, y, r), ans = 0;
			if (x) vecu = Get(u, v); else vecu = {u};
			if (y) vecv = Get(u, v); else vecv = {v};
			for (int i: vecu){
				for (int j: vecv){
					if (cal(i, j)<=r) ans++;
				}
			}
			printf("%d\n", ans);
		}
	}

}

namespace r2{

	int dep[N], ans[N], mid;

	void dfs(int u, int f){
		dep[u] = 0;
		for (int v: to[u]) if (v!=f) dfs(v, u), checkmax(dep[u], dep[v]);
		dep[u]++;
		// vec[dep[u]].pb(u);
	}

	void dfs2(int u, int f){
		int mx = 0, se = 0;
		for (int v: to[u]){
			if (dep[v]>mx) se = mx, mx = dep[v];
			else checkmax(se, dep[v]);
		}
		if (mx!=se){
			for (int v: to[u]) if (dep[v] == mx) ans[u] = v;
		}
		else mid = u;
		for (int v: to[u]){
			if (v == f) continue;
			dep[u] = 1+(dep[v] == mx ? se : mx);
			dfs2(v, u);
		}
	}

	void dfs3(int u, int f){
		dep[u] = 0;
		for (int v: to[u]) if (v!=f) dfs3(v, u), checkmax(dep[u], dep[v]);
		dep[u]++;
		vec[dep[u]].pb(u);
	}

	inline bool cmp(int x, int y){return son[x]<son[y];}

	inline void Do(int u){
		dfs3(u, 0); sum = Now = 0;
		for (int i = 1;i<=n;i++){
			for (int j: vec[i]){
				son[j].clear();
				for (int k: to[j]) if (dep[k]<dep[j]) son[j].pb(val[k]);
				sort(son[j].begin(), son[j].end(), greater<int>());
			}
			sort(vec[i].begin(), vec[i].end(), cmp);
			int lst = 0;
			for (int j: vec[i]){
				sum++;
				if (!lst || son[j]!=son[lst]) Now = sum;
				val[j] = Now, lst = j;
			}
		}
		for (int j: to[u]){
			if (val[j] == n-1) ans[u] = j;
		}
	}

	inline void solve(){
		int u, v, x, y, r;
		for (int i = 1;i<n;i++) read(u, v), to[u].pb(v), to[v].pb(u);
		dfs(1, 0); dfs2(1, 0); read(m);
		Do(mid);
		while (m--){
			read(u, v, x, y, r);
			printf("%d\n", (v == ans[u]) || (v == u));
		}
	}

}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c; read(c, n);
	if (5<=c && c<=8){brute::solve(); return 0;}
	if (c == 2){r1::solve(); return 0;}
	if (c == 1){juhua::solve(); return 0;}
	if (c == 3 || c == 4){r2::solve(); return 0;}
	return 0;
}