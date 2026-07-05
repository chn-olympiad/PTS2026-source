#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>

const int N = 1e5 + 10;
 
namespace solve1 {
	int n, m, deg[N], root;
	int F (int x, int y) {
		if (x == y) return 1;
		if (x == root) return 2;
		if (y == root) return 2;
		return 3;
	}
	void Main() {
		std::cin >> n;
		for (int i = 1, u, v; i < n; i++) {
			std::cin >> u >> v;
			deg[u]++, deg[v]++;
		}
		for (int i = 1; i <= n; i++)
			if (deg[i] == n - 1) root = i;
		std::cin >> m;
		for (int i = 1, s, t, opt1, opt2, r; i <= m; i++) {
			std::cin >> s >> t >> opt1 >> opt2 >> r;
			int ans = 0;
			std::vector < int > vec1, vec2;
			if (opt1 == 0) vec1.push_back(s);
			else {
				if (s == t) vec1.push_back(s);
				else if (s == root || t == root) vec1.push_back(s), vec1.push_back(t);
				else vec1.push_back(s), vec1.push_back(root), vec1.push_back(t);
			}
			if (opt2 == 0) vec2.push_back(t);
			else {
				if (s == t) vec2.push_back(s);
				else if (s == root || t == root) vec2.push_back(s), vec2.push_back(t);
				else vec2.push_back(s), vec2.push_back(root), vec2.push_back(t);
			}
			
			for (int x : vec1)
				for (int y : vec2) 
					ans += (F(x, y) <= r);
			std::cout << ans << '\n';
		}
	}
}

namespace solve2 {
	int n, m, sum[N];
	int dep[N], fa[N];
	std::vector < int > eg[N];
	void dfs (int x) {
		for (int to : eg[x]) {
			if (to == fa[x]) continue;
			fa[to] = x;
			dep[to] = dep[x] + 1;
			dfs(to);
		}
	}
	void add (int x, int y, int k) {
		while (x != y) {
			if (dep[x] < dep[y]) std::swap(x, y);
			sum[x] += k; x = fa[x];
		}
		sum[x] += k;
	}
	int getsum (int x, int y) {
		int ans = 0;
		while (x != y) {
			if (dep[x] < dep[y]) std::swap(x, y);
			ans += sum[x]; x = fa[x];
		}
		ans += sum[x];
		return ans;
	}
	void Main() {
		std::cin >> n;
		for (int i = 1, u, v; i < n; i++) {
			std::cin >> u >> v;
			eg[u].push_back(v); eg[v].push_back(u);
		}
		dfs(1);
		std::cin >> m;
		for (int i = 1, s, t, opt1, opt2, r; i <= m; i++) {
			std::cin >> s >> t >> opt1 >> opt2 >> r;
			int ans = 0;
			if (opt1 == 0) add(s, s, 1);
			else add(s, t, 1);
			if (opt2 == 0) ans = getsum(t, t);
			else ans = getsum(s, t);
			if (opt1 == 0) add(s, s, -1);
			else add(s, t, -1);
			std::cout << ans << '\n';
		}
	} 
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int type;
	std::cin >> type;
	if (type == 1) solve1::Main();
	solve2::Main();
	return 0;
}
