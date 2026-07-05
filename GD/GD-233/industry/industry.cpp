#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define pii pair<int, int>
#define ll long long
using namespace std;

const int maxn = 1e5 + 5;
int C, m, n;
vector<int> E[maxn];

namespace solve1{
	bool check(){
		return C == 1;
	}
	int rt;
	void solve(){
		rt = 1;
		for(int u = 1; u <= n; u++) if(E[u].size() >= 2) rt = u;
		while(m--){
			int s, t, o0, o1, r; cin >> s >> t >> o0 >> o1 >> r;
			vector<int> S, T;
			if(o0){
				S.pb(s); S.pb(t); S.pb(rt);
			}else{
				S.pb(s);
			}
			sort(S.begin(), S.end());
			S.erase(unique(S.begin(), S.end()), S.end());
			if(o1){
				T.pb(s); T.pb(t); T.pb(rt);
			}else{
				T.pb(t);
			}
			sort(T.begin(), T.end());
			T.erase(unique(T.begin(), T.end()), T.end());
			int ans = 0;
			for(int x : S) for(int y : T){
				int b = 0;
				if(x == rt){
					if(y == rt) b = 1;
					else b = 2;
				}else{
					if(y == x) b = 1;
					else if(y != rt) b = 3; 
					else b = 2;
				}
				ans += b <= r;
			} 
			cout << ans << '\n';
		}
	}
}

namespace solve2{
	bool check(){
		return 5 <= C && C <= 8;
	}
	const int mod = 1e9 + 9;
	const int base = 13131;
	int pw[maxn], fa[maxn], cnt[maxn], ans[maxn];
	vector<int> e[maxn], t[maxn];
	void dfs(int u, int FA){
		fa[u] = FA;
		for(int v : E[u]) if(v ^ FA) dfs(v, u), e[u].pb(v);
	}
	struct node{
		int u;
		node(int x){u = x;}
	};
	bool operator < (node x, node y){
		int u = x.u, v = y.u;
		int k = min(e[u].size(), e[v].size()) - 1;
		int l = 0, r = k, p = -1;
		while(l <= r){
			int mid = l + r >> 1;
			if(t[u][mid] != t[v][mid]) p = mid, r = mid - 1;
			else l = mid + 1;
		}
		if(p == -1) return e[u].size() < e[v].size();
		return ans[e[u][p]] < ans[e[v][p]];
	}
	bool operator > (node x, node y){return !(x < y);}
	bool operator == (node x, node y){
		int u = x.u, v = y.u;
		if(e[u].size() != e[v].size()) return 0;
		if(!e[u].size()) return 1;
		return t[u].back() == t[v].back();
	}
	priority_queue<node, vector<node>, greater<node>> q;
	
	void upd(int u){
		if(fa[u]){
			cnt[fa[u]]--;
			if(!cnt[fa[u]]){
				int x = fa[u];
				sort(e[x].begin(), e[x].end(), [](int x, int y){return ans[x] > ans[y];});
				vector<int>().swap(t[x]);
				t[x].resize(e[x].size());
				for(int i = 0; i < e[x].size(); i++) t[x][i] = (1ll * (i == 0 ? 0 : (int)t[x][i - 1]) * base + ans[e[x][i]]) % mod;
				q.push(node(x));
			}
		}
	}
	
	void solve(){
		pw[0] = 1; for(int i = 1; i <= n; i++) pw[i] = 1ll * pw[i - 1] * base % mod;
		while(m--){
			int s, t, o0, o1, r; cin >> s >> t >> o0 >> o1 >> r;
			for(int i = 1; i <= n; i++) cnt[i] = 0, vector<int>().swap(e[i]), ans[i] = 0;
			dfs(s, 0);
			for(int i = 1; i <= n; i++) if(!e[i].size()) q.push({i}); else cnt[i] = e[i].size();
			int tot = 0, las = 0;
			while(!q.empty()){
				int u = q.top().u; q.pop();
				if(las && node(u) == node(las)) ans[u] = tot;
				else ans[u] = ++tot;
				las = u;
				upd(u);
			}
			int x = 1; for(int i = 1; i <= n; i++) x += (ans[i] > ans[t]); cout << (x <= r) << '\n';
		}
	}
}

namespace segment{
#define ls (p << 1)
#define rs (p << 1 | 1)
	ll sum[maxn << 2], tag[maxn << 2];
	void add(int p, int l, int r, ll x){
		sum[p] += (r - l + 1) * x;
		tag[p] += x; 
	} 
	void pushdown(int p, int l, int r){
		if(tag[p]){
			int mid = l + r >> 1;
			ll x = tag[p];
			add(ls, l, mid, x); add(rs, mid + 1, r, x);
			tag[p] = 0;
		}
	}
	void update(int p, int l, int r, int L, int R, int x){
		if(L <= l && r <= R) return add(p, l, r, x), void();
		pushdown(p, l, r);
		int mid = l + r >> 1;
		if(L <= mid) update(ls, l, mid, L, R, x);
		if(mid < R) update(rs, mid + 1, r, L, R, x);
		sum[p] = sum[ls] + sum[rs];
	}
	ll query(int p, int l, int r, int L, int R){
		if(L <= l && r <= R) return sum[p];
		pushdown(p, l, r);
		int mid = l + r >> 1; ll s = 0;
		if(L <= mid) s += query(ls, l, mid, L, R);
		if(mid < R) s += query(rs, mid + 1, r, L, R);
		return s;
	}
}

namespace solve3{
	bool check(){
		return C == 2;
	}
	int fa[21][maxn], dep[maxn], siz[maxn], top[maxn], son[maxn], dfn[maxn], tot;
	int lca(int u, int v){
		if(dep[u] > dep[v]) swap(u, v);
		for(int i = 20; i >= 0; i--) if(dep[fa[i][v]] >= dep[u]) v = fa[i][v];
		if(u == v) return u;
		for(int i = 20; i >= 0; i--) if(fa[i][u] != fa[i][v]) u = fa[i][u], v = fa[i][v];
		return fa[0][u];
	}
	void dfs(int u, int FA){
		fa[0][u] = FA; dep[u] = dep[FA] + 1; for(int i = 1; i <= 20; i++) fa[i][u] = fa[i - 1][fa[i - 1][u]];
		siz[u] = 1;
		for(int v : E[u]) if(v ^ FA){
			dfs(v, u);
			siz[u] += siz[v];
			if(siz[son[u]] < siz[v]) son[u] = v;
		}
	}
	void dfs(int u, int fa, int x){
		top[u] = x;
		dfn[u] = ++tot;
		if(son[u]) dfs(son[u], u, x);
		for(int v : E[u]) if(v ^ fa && v ^ son[u]) dfs(v, u, v);
	}
	void upd(int u, int x){
		while(u){
			segment::update(1, 1, n, dfn[top[u]], dfn[u], x);
			u = fa[0][top[u]];
		}
	}
	int query(int u){
		ll s = 0;
		while(u){
			s += segment::query(1, 1, n,  dfn[top[u]], dfn[u]);
			u = fa[0][top[u]];
		}
		return s;
	}
	void upd(int u, int v, int x){
		upd(u, x); upd(v, x); upd(lca(u, v), -x); upd(fa[0][lca(u, v)], -x);
	}
	int query(int u, int v){
		return query(u) + query(v) - query(lca(u, v)) - query(fa[0][lca(u, v)]);
	}
	void solve(){
		dfs(1, 0);
		dfs(1, 0, 1);
		while(m--){
			int s, t, o0, o1, r; cin >> s >> t >> o0 >> o1 >> r;
			if(o0) upd(s, t, 1); else upd(s, s, 1);
			int d = 0;
			if(o1) d = query(s, t); else d = query(t, t);
			cout << d << '\n';
			if(o0) upd(s, t, -1); else upd(s, s, -1);
		}
	}
}

signed main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);	
	cin.tie(0);
	cout.tie(0);
	
	cin >> C;
	cin >> n;
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		E[u].pb(v); E[v].pb(u);
	}
	cin >> m;
	if(solve1::check()){
		solve1::solve();
		return 0;
	}
	if(solve2::check()){
		solve2::solve();
		return 0;
	}
	if(solve3::check()){
		solve3::solve();
		return 0;
	}
	
	return 0;
}
