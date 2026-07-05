#include <bits/stdc++.h>
using namespace std;
int c, n, to[200005], nxt[200005], hd[100005], ecnt, q, s, t, ox, oy, r;
void addedge(int u, int v) {
	to[++ecnt] = v;
	nxt[ecnt] = hd[u];
	hd[u] = ecnt;
}
int ST[100005][21], dep[100005];
void dfs(int u, int fa) {
	ST[u][0] = fa;
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == fa) {
			continue;
		}
		dep[v] = dep[u] + 1;
		dfs(v, u);
	}
}
int LCA(int u, int v) {
	if(dep[u] < dep[v]) {
		swap(u, v);
	}
	for(int i = 20; i >= 0; --i) {
		if(dep[u] - (1 << i) >= dep[v]) {
			u = ST[u][i];
		}
	}
	if(u == v) {
		return u;
	}
	for(int i = 20; i >= 0; --i) {
		if(ST[u][i] != ST[v][i]) {
			u = ST[u][i];
			v = ST[v][i];
		}
	}
	return ST[u][0];
}
int sonc[2005][2005];
bool compareeq(int u, int v) {
	if(sonc[u][0] != sonc[v][0]) {
		return false;
	}
	for(int i = 1; i <= sonc[u][0]; ++i) {
		int uu = sonc[u][i], vv = sonc[v][i];
		if(!compareeq(uu, vv)) {
			return false;
		}
	}
	return true;
}
bool comparebig(int u, int v) {
	for(int i = 1; i <= min(sonc[u][0], sonc[v][0]); ++i) {
		int uu = sonc[u][i], vv = sonc[v][i];
		if(comparebig(uu, vv)) {
			return true;
		}
		if(!compareeq(uu, vv)) {
			return false;
		}
	}
	if(sonc[u][0] > sonc[v][0]) {
		return true;
	}
	return false;
}
struct node {
	vector <node> to;
	int id;
	bool operator == (node x) {
		if(to.size() != x.to.size()) {
			return false;
		}
		for(int i = 0; i < to.size(); ++i) {
			if(!(to[i] == x.to[i])) {
				return false;
			}
		}
		return true;
	}
	bool operator < (node x) {
		for(int i = 0; i < min(to.size(), x.to.size()); ++i) {
			if(to[i] < x.to[i]) {
				return true;
			}
			if(!(to[i] == x.to[i])) {
				return false;
			}
		}
		return to.size() > x.to.size();
	}
} awa[2005];
int dis(int u, int v) {
	return dep[u] + dep[v] - 2 * dep[LCA(u, v)];
}
int rt, deg[100005];
int f(int u, int v) {
	if(u == v) {
		return 1;
	}
	if(u == rt) {
		return 2;
	}
	if(v == rt) {
		return 2;
	}
	return 3;
}
int qwqwq[100005];
void dfss(int u, int fa) {
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == fa) {
			continue;
		}
		dfss(v, u);
		++sonc[u][0];
		sonc[u][sonc[u][0]] = v;
	}
	sort(sonc[u] + 1, sonc[u] + sonc[u][0] + 1, comparebig);
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for(int i = 1, u, v; i <= n - 1; ++i) {
		cin >> u >> v;
		addedge(u, v);
		addedge(v, u);
		++deg[u];
		++deg[v];
	}
	dfs(1, 0);
	for(int i = 1; i <= 20; ++i) {
		for(int j = 1; j <= n; ++j) {
			ST[j][i] = ST[ST[j][i - 1]][i - 1];
		}
	}
	if(c == 1) {
		for(int i = 1; i <= n; ++i)	{
			if(deg[i] == n - 1) {
				rt = i;
				break;
			}
		}
	}
	cin >> q;
	while(q--) {
		cin >> s >> t >> ox >> oy >> r;
		if(c == 2) {
			if(ox == 0 && oy == 0) {
				cout << (s == t) << '\n';
			}
			if(ox == 0 && oy == 1) {
				cout << 1 << '\n';
			}
			if(ox == 1 && oy == 0) {
				cout << 1 << '\n';
			}
			if(ox == 1 && oy == 1) {
				cout << dis(s, t) + 1 << '\n';
			}
		}
		else if(c == 1) {
			vector <int> check1, check2;
			check1.clear(); check2.clear();
			if(ox == 0) {
				check1.push_back(s);
			}
			else {
				check1.push_back(s);
				if(s != t) {
					check1.push_back(t);
				}
				if(s != rt && t != rt && s != t) {
					check1.push_back(rt);
				}
			}
			if(oy == 0) {
				check2.push_back(t);
			}
			else {
				check2.push_back(s);
				if(s != t) {
					check2.push_back(t);
				}
				if(s != rt && t != rt && s != t) {
					check2.push_back(rt);
				}
			}
			int ans = 0;
			for(int i = 0; i < check1.size(); ++i) {
				for(int j = 0; j < check2.size(); ++j) {
					int u = check1[i], v = check2[j];
					ans += (f(u, v) <= r);
				}
			}
			cout << ans << '\n';
		}
		else {
			for(int i = 1; i <= n; ++i) {
				sonc[i][0] = 0;
				qwqwq[i] = i;
			}
			dfss(s, 0);
			sort(qwqwq + 1, qwqwq + n + 1, comparebig);
			for(int i = 1; i <= n; ++i) {
				if(qwqwq[i] == t) {
					int j = i;
					while(compareeq(qwqwq[j - 1], qwqwq[i])) {
						--j;
					}
					cout << (j <= r) << '\n';
					break;
				}
			}
		}
	}
	return 0;
}