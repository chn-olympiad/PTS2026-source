#include <bits/stdc++.h>
using namespace std;
int cmp(int x, int y);
struct Cmp {
	bool operator ()(const int& a, const int& b) const {
		return cmp(a, b) > 0;
	}
};
struct Set {
	multiset<int, Cmp> el;
	void operator |=(const Set& other) {
		for (auto e : other.el) {
			el.insert(e);
		}
	}
	void insert(const int s) {
		el.insert(s);
	}
};
vector<Set> a;
int CMP[2010][2010];

int cmp(int x, int y) {
	if (CMP[x][y] != 0x3f3f3f3f) return CMP[x][y];
	for (auto i = a[x].el.begin(), j = a[y].el.begin(); ; ++i, ++j) {
		if (i == a[x].el.end() && j == a[y].el.end()) return CMP[x][y] = 0;
		if (i == a[x].el.end()) {
			return CMP[x][y] = -1;
		}
		if (j == a[y].el.end()) {
			return CMP[x][y] = 1;
		}
		int r = cmp(*i, *j);
		if (r != 0) {
			return CMP[x][y] = r;
		}
	}
	return CMP[x][y] = 0;
}


int c;
int m, n;

vector<vector<int>> g;

void dfs(int u, int f) {
	for (int v : g[u]) {
		if (v == f) continue;
		dfs(v, u);
		a[u] |= a[v];
		a[u].insert(v);
	}
}

void solve00(int s, int t, int r) {
	memset(CMP, 0x3f, sizeof CMP);
	a.assign(n + 1, Set());
	dfs(s, 0);
	int ans = 1;
	for (int i = 1; i <= n; i++) {
	//	print(i) << endl;
		ans += (cmp(i, t) > 0); 
	}
	cout << (ans <= r) << endl;
}
	int rt, r;
	int solve(int s, int t, int oy) {

				if (oy == 0) {
					if (s == rt) {
						if (t == rt) return (1 <= r);
						else return (2 <= r);
					} else {
						int rk;
						if (t == s) rk = 1;
						else if (t == rt) rk = 2;
						else rk = 3;
						return (rk <= r);
					}
				} else {
					if (s == rt) {
						if (t == rt) return (1 <= r);
						else return (1 <= r) + (2 <= r);
					} else {
						int rk;
						if (t == s) rk = 1;
						else if (t == rt) rk = 2;
						else rk = 3;
						int ans = 0;
						for (int i = 1; i <= rk; i++) {
							ans += (i <= r);
						}
						return ans;
					}
				}
				
	}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	g.assign(n + 1, vector<int>());
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u); 
	}
	if (c == 1) {
		if (g[1].size() == 1) {
			rt = g[1][0];
		} else {
			rt = 1;
		}
	}
	cin >> m;
	while (m--) {
		int s, t, ox, oy;
		cin >> s >> t >> ox >> oy >> r;
		if (c == 1) {
			if (ox == 0) {
				cout << solve(s, t, oy) << endl;
			} else {
				if (s == rt) {
					if (t == rt) cout << solve(s, t, oy) << endl;
					else cout << solve(s, t, oy) + solve(t, t, oy) << endl;
				} else {
					if (t == s) cout << solve(t, t, oy) << endl; 
					else if (t == rt) cout << solve(s, t, oy) + solve(t, t, oy) << endl;
					else cout << solve(s, t, oy) + solve(rt, t, oy) + solve(t, t, oy) << endl;
				}
			}
		}
		if (c == 2) {
			int ans = 0;
			if (ox == 0) {
				if (oy == 0) {
					ans = (s == t);
				} else {
					ans = 1;
				}
			}
			if (ox == 1) {
				if (oy == 0) {
					ans = 1;
				} else {
					ans = 111;
				}
			}
			cout << ans <<endl;
			continue;
		}
		if (ox == 0 && oy == 0) {
			solve00(s, t, r);
			continue;
		}
	}
	return 0;
}
