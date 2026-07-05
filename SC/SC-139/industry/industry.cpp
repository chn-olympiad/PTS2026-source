#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int ID, n, m;
string s[N];
vector <int> g[N];
vector <string> a, val;

void dfs(int u, int fa) {
	a.clear();
	for (int v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		a.push_back(s[v]);
	}
	sort(a.begin(), a.end());
	s[u] = "{";
	for (string str : a)
		s[u] += str;
	s[u] += '}';
	val.push_back(s[u]);
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> ID >> n;
	for (int i = 1; i < n; ++i) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	while (m--) {
		int u, v, ox, oy, r;
		cin >> u >> v >> ox >> oy >> r;
		val.clear();
		dfs(u, 0);
		sort(val.begin(), val.end());
		auto it = find(val.begin(), val.end(), s[v]);
		int rnk = it - val.begin() + 1;
		puts(rnk <= r ? "1" : "0");
	}
	fclose(stdin), fclose(stdout);
	return 0;
}