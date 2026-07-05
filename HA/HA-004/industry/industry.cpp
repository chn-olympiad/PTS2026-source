#include <bits/stdc++.h>
using namespace std;
void solve1() {
	int n, q, p = -1; cin >> n;
	vector<int> cnt(n + 10);
	for (int i = 1; i < n; i++) {
		int x, y; cin >> x >> y;
		cnt[x]++, cnt[y]++;
	}
	for (int i = 1; i <= n; i++)
		if (cnt[i] == n - 1)
			p = i;
	cin >> q;
	for (int qid = 1; qid <= q; qid++) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (s == t) ox = oy = 0;
		int cnt1 = 0, cnt2 = 0, cnt3 = 0;
		auto calc = [&](int a, int b) {
			if (a == p) {
				if (b == p) cnt1++;
				else cnt2++;
			}
			else {
				if (a == b) cnt1++;
				else if (b == p) cnt2++;
				else cnt3++;
			}
		};
		vector<int> vec1, vec2;
		if (ox == 0) vec1.push_back(s);
		else {
			if (s == p || t == p) vec1.push_back(s + t - p), vec1.push_back(p);
			else vec1.push_back(s), vec1.push_back(p), vec1.push_back(t);
		}
		if (oy == 0) vec2.push_back(t);
		else {
			if (s == p || t == p) vec2.push_back(s + t - p), vec2.push_back(p);
			else vec2.push_back(s), vec2.push_back(p), vec2.push_back(t);
		}
		for (int a : vec1)
			for (int b : vec2)
				calc(a, b);
		if (r == 1) cout << cnt1 << '\n';
		else if (r == 2) cout << cnt1 + cnt2 << '\n';
		else cout << cnt1 + cnt2 + cnt3 << '\n';
	}
}
void solve2() {
	int n, q; cin >> n;
	vector<vector<int>> g(n + 10);
	for (int i = 1; i < n; i++) {
		int x, y; cin >> x >> y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	vector<int> dep(n + 10);
	vector<vector<int>> f(n + 10, vector<int>(20));
	function<void(int, int)> dfs = [&](int p, int fa) {
		f[p][0] = fa, dep[p] = dep[fa] + 1;
		for (int i = 1; i <= 19; i++)
			f[p][i] = f[f[p][i - 1]][i - 1];
		for (int ed : g[p])
			if (ed != fa)
				dfs(ed, p);
	};
	auto lca = [&](int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		for (int i = 19; i >= 0; i--)
			if (dep[f[x][i]] >= dep[y])
				x = f[x][i];
		if (x == y) return x;
		for (int i = 19; i >= 0; i--)
			if (f[x][i] != f[y][i])
				x = f[x][i], y = f[y][i];
		return f[x][0];
	};
	dfs(1, 0);
	cin >> q;
	for (int qid = 1; qid <= q; qid++) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 0 && oy == 0) cout << (s == t ? "1\n" : "0\n");
		else if (ox == 1 && oy == 1) {
			int p = lca(s, t);
			cout << dep[s] + dep[t] - 2 * dep[p] + 1 << '\n';
		}
		else cout << "1\n";
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int c; cin >> c;
	if (c == 1) solve1();
	if (c == 2) solve2();
	return 0;
}
