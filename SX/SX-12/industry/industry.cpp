#include <bits/stdc++.h>
#define file(name, suf) ""#name"."#suf""
#define input(name) freopen(file(name, in), "r", stdin)
#define output(name) freopen(file(name, out), "w", stdout)
#define mp std::make_pair
#ifdef LOCAL
template<typename T1, typename T2, typename = std::enable_if_t<!std::is_pointer<T1>::value && !std::is_pointer<T2>::value>>
std::ostream& operator << (std::ostream& out, const std::pair<T1, T2>& a) {
	return out << "(" << a.first << ", " << a.second << ")";
}
template<typename T, typename = decltype(std::declval<T>().begin()), typename = std::enable_if_t<!std::is_same<std::decay<T>, std::string>::value>>
std::ostream& operator << (std::ostream& out, const T& a) {
	auto n = a.size();
	out << "{";
	for (auto& x : a) out << x << (--n ? ", " : "");
	return out << "}";
}
template<typename T, typename = std::enable_if_t<std::is_pointer<T>::value>>
std::ostream& operator << (std::ostream& out, const std::pair<T, T>& a) {
	out << "{";
	for (auto i = a.first; a.second - a.first > 0; i++) out << *i << (a.second - a.first > 1 ? ", " : "");
	return out << "}";
}
void print(auto &&...arg) {
	bool fr = true;
	((std::cerr << (fr ? "" : ", ") << arg, fr = false), ...);
}
#define Debug(...) std::cerr << "@" << __LINE__ << " : [" << #__VA_ARGS__ << "] = {", print(__VA_ARGS__), std::cerr << "}\n";
#else
#define Debug(...) void();
#endif

constexpr int N = 1e5 + 10;
int c, n, m;

void sub1() {
	static int root, cnt[N];
	std::cin >> n;
	for (int i = 1, u, v; i < n; i++) std::cin >> u >> v, ++cnt[u], ++cnt[v];
	for (int i = 1; i <= n; i++) if (cnt[i] == n - 1) root = i;
	std::cin >> m;
	for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
		std::cin >> s >> t >> ox >> oy >> r;
		if (!ox && !oy) {
			int rk;
			if (s == root) rk = 1 + (t != root);
			else rk = 1 + (t != root && t != s) + (t != s);
			std::cout << int(rk <= r) << '\n';
		} else if (!ox) {
			if (s == root) {
				if (r >= 2) {
					if (s == t) std::cout << "1\n";
					else std::cout << "2\n";
				} else {
					std::cout << "1\n";
				}
			} else {
				if (r >= 3) {
					if (t == root) std::cout << "2\n";
					else std::cout << "3\n";
				} else std::cout << r << "\n";
			}
		} else if (!oy) {
			if (s == root) {
				if (t == s) std::cout << "1\n";
				else std::cout << std::min(r, 2) << "\n";
			} else if (t == root) {
				std::cout << std::min(r, 2) << "\n";
			} else {
				if (s == t) std::cout << "1\n";
				else std::cout << std::min(r, 3) << "\n";
			}
		} else {
			if (s == t) {
				std::cout << "1\n";
			} else {
				if (s == root || t == root) {
					std::cout << 2 * std::min(r, 2) << "\n";
				} else {
					if (r >= 3) std::cout << "9\n";
					else if (r == 2) std::cout << "7\n";
					else std::cout << "3\n";
				}
			}
		}
	}
}

int idx, dfn[N], dep[N], st[std::__lg(N) + 5][N];
std::vector<int> e[N];

void dfssub2(int u, int f) {
	dep[u] = dep[f] + 1, dfn[u] = ++idx, st[0][dfn[u]] = dep[f];
	for (auto& v : e[u]) if (v != f) dfssub2(v, u);
}

int querysub2(int u, int v) {
	if (u == v) return 1;
	int res = dep[u] + dep[v];
	u = dfn[u], v = dfn[v];
	if (u > v) std::swap(u, v);
	int k = std::__lg(v - (++u) + 1);
	return res - 2 * std::min(st[k][u], st[k][v - (1 << k) + 1]) + 1;
}

void sub2() {
	std::cin >> n;
	for (int i = 1, u, v; i < n; i++) std::cin >> u >> v, e[u].emplace_back(v), e[v].emplace_back(u);
	dfssub2(1, 0), std::cin >> m;
	for (int i = 1; (1 << i) <= n; i++) for (int j = 2; j + (1 << i) - 1 <= n; j++) st[i][j] = std::min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
	for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
		std::cin >> s >> t >> ox >> oy >> r;
		if (!ox && !oy) std::cout << int(s == t) << "\n";
		else if (!ox || !oy) std::cout << "1\n";
		else std::cout << querysub2(s, t) << "\n";
	}
}

constexpr int M = 20;
int cmp[M][M], top[N], siz[N];
std::vector<int> res[N];

inline int compare(int a, int b) {
	// Debug(a, b, cmp[a][b]);
	// Debug(a, b, cmp[a][b]);
	if (cmp[a][b] != -1) return cmp[a][b];
	// Debug(res[a], res[b]);
	for (int i = 0; i < std::min(res[a].size(), res[b].size()); i++) {
		int ck = compare(res[a][i], res[b][i]);
		if (ck != 1) return cmp[b][a] = 2 - ck, cmp[a][b] = ck;
	}
	if (res[a].size() > res[b].size()) return cmp[b][a] = 0, cmp[a][b] = 2;
	else if (res[a].size() < res[b].size()) return cmp[b][a] = 2, cmp[a][b] = 0;
	else return cmp[a][b] = cmp[b][a] = 1;
}

void dfs(int u, int f) {
	res[u].clear(), siz[u] = 1;
	int d = 0;
	for (auto& v : e[u]) if (v != f) {
		dfs(v, u), siz[u] += siz[v], d = std::max(d, top[v]);
		if (n <= 10) {
			for (auto& x : res[v]) res[u].emplace_back(x);
			res[u].emplace_back(v);
		}
	}
	top[u] = d + 1;
	if (n <= 10) {
		std::sort(res[u].begin(), res[u].end(), [&](const int& a, const int& b) {
			int rk = compare(a, b);
			if (rk == 1) return a < b;
			else return rk > 0;
		});
	}
}

void solve() {
	if (c == 1) sub1();
	if (c == 2) sub2();
	std::cin >> n;
	for (int i = 1, u, v; i < n; i++) std::cin >> u >> v, e[u].emplace_back(v), e[v].emplace_back(u);
	std::cin >> m;
	if (n <= 10) {
		for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
			std::cin >> s >> t >> ox >> oy >> r;
			if (!ox && !oy) {
				memset(cmp, -1, sizeof cmp);
				dfs(s, 0);
				int rk = 1;
				for (int i = 1; i <= n; i++) if (i != t) {
					if (compare(i, t) == 2) ++rk;
				}
				std::cout << int(rk <= r) << '\n';
			}
		}
	} else {
		for (int i = 1, s, t, ox, oy, r; i <= m; i++) {
			std::cin >> s >> t >> ox >> oy >> r;
			if (!ox && !oy) {
				dfs(s, 0);
				int rk = 1;
				for (int i = 1; i <= n; i++) if (i != t) {
					if (top[i] > top[t]) ++rk;
					else if (top[i] == top[t] && siz[i] > siz[t]) ++rk;
				}
				std::cout << int(rk <= r) << '\n';
			}
		}
	}
}

int main() {
#ifdef LOCAL
#else
	input(industry), output(industry);
#endif
	std::cin.tie(nullptr)->sync_with_stdio(false);
	int _ = 1;
	std::cin >> c;
	while (_--) solve();
	return 0;
}