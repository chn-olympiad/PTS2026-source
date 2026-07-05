#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<queue>
#include<unordered_map>
#include<cassert>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
const int N = 100010;
int cs, n;

void solve_flower(){
	static vector<int> e[N];
	rep(i, 1, n-1){
		int x, y; scanf("%d%d", &x, &y);
		e[x].push_back(y), e[y].push_back(x);
	}
	int rt = 1;
	rep(i, 2, n) if((int)e[i].size() == n-1) rt = i;
	auto ch = [&](int x, int y) -> vector<int> {
		if(x == y) return {x};
		if(x == rt || y == rt) return {x, y};
		return {x, y, rt};
	};
	auto calc = [&](int x, int y) -> int {
		if(x == rt) return y==rt ? 1 : 2;
		return y==x ? 1 : (y == rt ? 2 : 3);
	};
	int T; scanf("%d", &T); while(T--){
		int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		int ans = 0;
		for(int i : ch(s, ox ? t : s)) for(int j : ch(t, oy ? s : t))
			ans += calc(i, j) <= r;
		printf("%d\n", ans);
	}
}

namespace SOLVE2{
	vector<int> e[N];
	int f[N][17], dep[N];
	void dfs(int x, int fa){
		f[x][0] = fa; dep[x] = dep[fa] + 1;
		rep(i, 1, 16) f[x][i] = f[f[x][i-1]][i-1];
		for(int &y : e[x]) if(y ^ fa) dfs(y, x);
	}
	int lca(int x, int y){
		if(dep[x] < dep[y]) swap(x, y);
		per(i, 16, 0) if(dep[f[x][i]] >= dep[y]) x = f[x][i];
		if(x == y) return x;
		per(i, 16, 0) if(f[x][i] ^ f[y][i]) x = f[x][i], y = f[y][i];
		return f[x][0];
	}
	int dis(int x, int y) {return dep[x] + dep[y] - dep[lca(x, y)]*2;}
	void solve(){
		rep(i, 1, n-1){
			int x, y; scanf("%d%d", &x, &y);
			e[x].push_back(y), e[y].push_back(x);
		}
		dfs(1, 0);
		int T; scanf("%d", &T); while(T--){
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(s == t) puts("1");
			else if(!ox && !oy) puts("0");
			else if(ox && oy) printf("%d\n", dis(s, t)+1);
			else puts("1");
		}
	}
}

int h[N], ce = 1, tot;
struct edge {int to, nxt;} e[N<<1];
void add_edge(int x, int y) {e[++ce] = {y, h[x]}; h[x] = ce;}
int rk[N<<1], deg[N<<1];
vector<int> g[N<<1], v[N<<1];
struct dat {int x;};
int cmp(int x, int y){
	rep(i, 0, (int)min(g[x].size(), g[y].size())-1)
		if(g[x][i] < g[y][i]) return -1;
		else if(g[x][i] > g[y][i]) return 1;
	if(g[x].size() < g[y].size()) return -1;
	else if(g[x].size() > g[y].size()) return 1;
	return 0;
}
bool operator < (const dat &x, const dat &y) {return cmp(x.x, y.x) > 0;}

void init(){
	rep(i, 2, ce) for(int y = h[e[i].to]; y; y = e[y].nxt) if(y^i^1)
		v[y].push_back(i), deg[i]++;
	rep(i, 2, ce) g[i].clear();
	priority_queue<dat> q;
	rep(i, 2, ce) if(!deg[i]) q.push({i});
	int lst = 0;
	while(!q.empty()){
		int x = q.top().x; q.pop();
		// fprintf(stderr, "%d\n", x);
		int t = cmp(x, lst); assert(t >= 0);
		if(!lst || t) rk[x] = rk[lst] + 1;
		else rk[x] = rk[lst];
		lst = x;
		for(int &y : v[x]){
			g[y].push_back(rk[x]);
			if(!--deg[y]){
				reverse(g[y].begin(), g[y].end());
				q.push({y});
			}
		}
	}
	tot = rk[lst]+1; rk[1] = tot;
}

namespace SOLVE34{
	unordered_map<int, bool> mp[N];
	void solve(){
		rep(i, 1, n){
			int mx = 0;
			for(int y = h[i]; y; y = e[y].nxt) mx = max(mx, rk[y]);
			for(int y = h[i]; y; y = e[y].nxt)
				if(rk[y] == mx) mp[i][e[y].to] = 1;
		}
		int T; scanf("%d", &T); while(T--){
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(s == t) puts("1");
			else if(mp[s].find(t) != mp[s].end()) puts("1");
			else puts("0");
		}
	}
}

namespace BF{
	static const int N = 2010;
	int id[N], f[N][N], cnt[N<<1];
	void dfs(int x, int fa){
		for(int y = h[x]; y; y = e[y].nxt) if(e[y].to ^ fa)
			id[e[y].to] = y, dfs(e[y].to, x);
	}
	void init(int rt){
		dfs(rt, 0);
		id[rt] = 1;
		rep(i, 1, tot) cnt[i] = 0;
		rep(i, 1, n) cnt[rk[id[i]]]++;
		per(i, tot, 1) cnt[i] += cnt[i+1];
		rep(i, 1, n) f[rt][i] = cnt[rk[id[i]]+1]+1;
	}
	void solve(){
		rep(i, 1, n) init(i);
		// rep(i, 1, n) fprintf(stderr, "%d ", rk[18][i]);
		// fprintf(stderr, "\n");
		int T; scanf("%d", &T); while(T--){
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			printf("%d\n", f[s][t] <= r);
		}
	}
}

int q, ans[N], id[N];
vector<pair<pair<int, int>, int>> que[N];
struct BIT{
	int t[N<<1];
	void add(int x, int val){
		x = tot-x+1;
		for(; x <= tot; x += x & -x) t[x] += val;
	}
	int query(int x){
		x = tot-x+1;
		int ret = 0;
		for(; x; x ^= x & -x) ret += t[x];
		return ret;
	}
};
BIT bit;

void dfs1(int x, int fa){
	if(!fa) id[x] = 1, bit.add(rk[1], 1);
	for(int y = h[x]; y; y = e[y].nxt) if(e[y].to ^ fa)
		dfs1(e[y].to, x), id[e[y].to] = y, bit.add(rk[y], 1);
}
void dfs2(int x, int lst){
	if(lst){
		bit.add(rk[lst], -1);
		bit.add(rk[lst^1], 1);
		id[x] = 1, id[e[lst^1].to] = lst^1;
	}
	for(auto &y : que[x])
		ans[y.second] = bit.query(rk[id[y.first.first]]+1)+1 <= y.first.second;
	for(int y = h[x]; y; y = e[y].nxt) if(y ^ lst ^ 1)
		dfs2(e[y].to, y);
	if(lst){
		bit.add(rk[lst], 1);
		bit.add(rk[lst^1], -1);
		id[x] = lst, id[e[lst^1].to] = 1;
	}
}

void solve00(){
	scanf("%d", &q);
	rep(i, 1, q){
		int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		que[s].push_back({{t, r}, i});
	}
	dfs1(1, 0);
	dfs2(1, 0);
	rep(i, 1, q) printf("%d\n", ans[i]);
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &cs, &n);
	if(cs == 1) {solve_flower(); return 0;}
	if(cs == 2) {SOLVE2::solve(); return 0;}
	rep(i, 1, n-1){
		int x, y; scanf("%d%d", &x, &y);
		add_edge(x, y), add_edge(y, x);
	}
	init();
	solve00(); return 0;
	// if(3 <= cs && cs <= 4) {SOLVE34::solve(); return 0;}
	// if(5 <= cs && cs <= 8) {BF::solve(); return 0;}
	return 0;
}
// g++ -std=c++14 -O2 -Wall -Wextra -Wno-unused-result -fsanitize=undefined industry.cpp -o industry && ./industry