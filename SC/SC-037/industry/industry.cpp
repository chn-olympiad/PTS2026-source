#include <bits/stdc++.h>
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL

using namespace std;

int tid, n, q, qs[100010], qt[100010], qox[100010], qoy[100010], qr[100010], deg[100010], a[2010][2010], dep[100010], fa[100010], het[100010];
vector<int> e[100010];

void solve1() {
	rep (i,1,n) for (int j : e[i]) ++ deg[j];
	int rt;
	for (rt = 1; rt < n; ++ rt) if (deg[rt] > 1) break;
	rep (i,1,q) {
		set<int> X, Y;
		if (qox[i]) {
			X.insert(qs[i]);
			X.insert(qt[i]);
			if (qs[i] != qt[i]) X.insert(rt);
		} else X.insert(qs[i]);
		if (qoy[i]) {
			Y.insert(qs[i]);
			Y.insert(qt[i]);
			if (qs[i] != qt[i]) Y.insert(rt);
		} else Y.insert(qt[i]);
		int cnt = 0;
		for (int x : X) for (int y : Y) {
			int f = x == y ? 1 : (x == rt ? 2 : (y == rt ? 2 : 3));
			if (f <= qr[i]) ++ cnt;
		}
		cout << cnt << '\n';
	}
}

void solve2() {
	
}

void solve3() {
	
}

vector<int> vec[100010];

void DFS1(int u, int p) {
	dep[u] = dep[fa[u] = p] + 1;
	het[u] = 1;
	for (int v : e[u]) if (v != p) {
		DFS1(v, u);
		het[u] = max(het[u], het[v] + 1);
	}
}

void solve4() {
	rep (i,1,n) {
		DFS1(i, 0);
		rep (i,1,n) vector<int>().swap(vec[i]);
		rep (i,1,n) vec[het[i]].emplace_back(i);
		
		auto cmp_son = [&] (int x, int y) {
			return a[i][x] < a[i][y];
		};
		
		int tot = 0;
		rep (j,1,n) {
			tot += vec[j].size();
			int bg = n - tot + 1;
			for (int u : vec[j]) sort(e[u].begin(), e[u].end(), cmp_son);
			
			auto cmp = [&] (int x, int y) {
				vector<int> A, B;
				for (int u : e[x]) if (u != fa[x]) A.emplace_back(u);
				for (int u : e[y]) if (u != fa[y]) B.emplace_back(u);
				int L = min(A.size(), B.size());
				rep (j,0,L - 1) if (a[i][A[j]] < a[i][B[j]]) return true;else if (a[i][A[j]] > a[i][B[j]]) return false;
				if (A.size() > B.size()) return true;
				return false;
			};
			
			auto check_eq = [&] (int x, int y) { return !cmp(x, y) && !cmp(y, x); };
			
			sort(vec[j].begin(), vec[j].end(), cmp);
			int lst = -1;
			for (int x : vec[j]) {
				if (lst == -1) a[i][x] = bg;
				else {
					if (check_eq(x, lst)) a[i][x] = bg;
					else a[i][x] = ++ bg;
				}
				lst = x;
			}
		}
	}
//	rep (i,1,n) rep (j,1,n) cerr << a[i] << " \"
	rep (i,1,q) {
		if (qr[i] >= a[qs[i]][qt[i]]) cout << 1 << '\n';
		else cout << 0 << '\n';
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> tid >> n;
	rep (i,2,n) {
		int u, v;
		cin >> u >> v;
		e[u].emplace_back(v), e[v].emplace_back(u);
	}
	cin >> q;
	rep (i,1,q) cin >> qs[i] >> qt[i] >> qox[i] >> qoy[i] >> qr[i];
	if (tid == 1) solve1();
	else if (tid == 2) solve2();
	else if (tid >= 3 && tid <= 4) solve3();
	else if (tid >= 5 && tid <= 8) solve4();
	return 0;
}

/*
5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/