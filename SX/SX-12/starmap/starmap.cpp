#include <bits/stdc++.h>
#include "starmap.h"
#define mp std::make_pair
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

constexpr int N = 20;
int idx, id[N][N];
std::vector<int> dt;
std::vector<std::vector<int>> rev;
std::map<int, int> op[510], dp[510];

void init(int c, int t) {

}

void report(int c);
void invert(std::vector<int> s);

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	idx = 0, dt.clear(), rev.clear();
	for (int i = 0; i <= p; i++) op[i].clear(), dp[i].clear();
	for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) id[i][j] = id[j][i] = ++idx;
	for (int s = 3; s < 1 << n; s++) if (__builtin_popcount(s) == k) {
		std::vector<int> x;
		for (int i = 0; i < n; i++) if (s >> i & 1) x.emplace_back(i + 1);
		rev.emplace_back(x), dt.emplace_back(0);
		for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) dt.back() ^= (1 << id[x[i]][x[j]]);
	}
	int st = 0;
	for (int i = 0; i < m; i++) st += (1 << id[u[i]][v[i]]);
	int ans = __builtin_popcount(st), lp = 0, cur = st;
	dp[0][st] = 1;
	p = std::min(p, (int)rev.size());
	for (int i = 0; i < p; i++) {
		for (auto& [s, v] : dp[i]) {
			for (int j = 0; j < rev.size(); j++) {
				if (__builtin_popcount(s ^ dt[j]) < __builtin_popcount(s)) continue;
				if (dp[i + 1].find(s ^ dt[j]) != dp[i + 1].end()) continue;
				dp[i + 1][s ^ dt[j]] = 1, op[i + 1][s ^ dt[j]] = j;
				if (__builtin_popcount(s ^ dt[j]) > ans) {
					ans = __builtin_popcount(s ^ dt[j]), lp = i + 1, cur = s ^ dt[j];
				}
			}
		}
	}
	report(ans);
	std::vector<int> opt;
	while (lp) {
		opt.emplace_back(op[lp][cur]);
		cur ^= dt[op[lp][cur]], lp--;
	}
	while (!opt.empty()) {
		invert(rev[opt.back()]);
		opt.pop_back();
	}
}