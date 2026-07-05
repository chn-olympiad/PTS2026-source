#include<bits/stdc++.h>
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
struct node {
	multiset<node> ms;
	bool operator>(const node &oth) const {
		auto &x = ms;
		auto &y = oth.ms;
		for (auto it1 = x.rbegin(), it2 = y.rbegin(); it1 != x.rend() && it2 != y.rend(); it1++, it2++) {
			if (*it1 > *it2)return 1;
			else if (*it2 > *it1)return 0;
		}
		return x.size() > y.size();
	}
	bool operator<(const node &oth)const {
		return oth > (*this);
	}
};
int c;
int n, q;
vector<int> grh[100005];
//#define Size(x) (int(x.size()))
namespace sol_Flower {
	int center = -1;
	bool check(int x, int y, int r) {
		if (r == 1)return (x == y);
		else {
			if (int(grh[x].size()) == n - 1) {
				return 1;
			} else {
				if (r == 2)return (int(grh[y].size()) != 1) || (x == y);
				else return 1;
			}
		}
		return 0;
	}
	int init() {
		nmf(i, 1, n) {
			if (int(grh[i].size()) == n - 1) {
				center = i;
				break;
			}
		}
		return center;
	}
	void solve() {
		cin >> q;
		while (q--) {
			int s, t, os, ot, r;
			cin >> s >> t >> os >> ot >> r;
			int res = 0;
			res += check(s, t, r);
			if (os)res += check(t, t, r);
			if (ot)res += check(s, s, r);
			if (s != center && t != center)  {
				if (os)res += check(center, t, r);
				if (ot)res += check(s, center, r);
				if (os && ot) {
					res += check(center, center, r);
					res += check(center, s, r);
					res += check(t, center, r);
					res += check(t, s, r);
				}
			}
			cout << res << '\n';
		}
	}
}

namespace sol_r1 {
	int fa[100005], top[100005], sz[100005], hson[100005], dep[100005];
	void dfs1(int u) {
		sz[u] = 1;
		dep[u] = dep[fa[u]] + 1;
		for (auto v : grh[u]) {
			if (v == fa[u])continue;
			fa[v] = u;
			dfs1(v);
			sz[u] += sz[v];
			if (sz[v] > sz[hson[u]])hson[u] = v;
		}
	}
	void dfs2(int u, int tp) {
		top[u] = tp;
		for (auto v : grh[u]) {
			if (v != fa[u]) {
				dfs2(v, (v != hson[u]) ? v : tp);
			}
		}
	}
	void init() {
		dfs1(1);
		dfs2(1, 1);
	}
	int LCA(int x, int y) {
		if (dep[x] < dep[y])swap(x, y);
		while (top[x] != top[y]) {
			if (dep[top[x]] >= dep[top[y]])x = fa[top[x]];
			else y = fa[top[y]];
		}
		return dep[x] > dep[y] ? y : x;
	}
	int dist(int x, int y) {
		return dep[x] + dep[y] - dep[LCA(x, y)] * 2;
	}
}

namespace sol_bf {
	node a[12][12];
	int root;
	void dfs(int u, int fa) {
		for (auto v : grh[u]) {
			if (v == fa)continue;
			dfs(v, u);
			a[root][u].ms.insert(a[root][v]);
		}
	}
	void solve() {
		nmf(i, 1, n) {
			root = i;
			dfs(i, 0);
		}
		cin >> q;
		while (q--) {
			int s, t, os, ot, r;
			cin >> s >> t >> os >> ot >> r;
			int f = 1;
			nmf(i, 1, n)if (a[s][t] < a[s][i])f++;
			cout << (f <= r) << '\n';
		}
	}
}

void solve() {
	cin >> n;
	nmf(i, 2, n) {
		int ui, vi;
		cin >> ui >> vi;
		grh[ui].emplace_back(vi);
		grh[vi].emplace_back(ui);
	}
	if (sol_Flower::init() != -1) {
		sol_Flower::solve();
		return;
	}
	if (n <= 10) {
		sol_bf::solve();
		return;
	}
	sol_r1::init();
	cin >> q;
	while (q--) {
		int s, t, os, ot, r;
		cin >> s >> t >> os >> ot >> r;
		if (r == 1) {
			int res = int(s == t);
			if (os ^ ot)res = 1;
			if (os && ot)res += sol_r1::dist(s, t) + int(s != t);
			cout << res << '\n';
		}
	}
	return;
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c;
	solve();
}