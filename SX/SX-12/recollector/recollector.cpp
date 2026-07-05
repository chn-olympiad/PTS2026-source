#include <bits/stdc++.h>
#define file(name, suf) ""#name"."#suf""
#define input(name) freopen(file(name, in), "r", stdin)
#define output(name) freopen(file(name, out), "w", stdout)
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
    for (auto i = a.first; a.second - i > 0; i++) out << *i << (a.second - i > 1 ? ", " : "");
    return out << "}";
}
void print(auto &&...arg) {
    bool fr = true;
    ((std::cerr << (fr ? "" : ", ") << arg, fr = false), ...);
}
#define Debug(...) std::cerr << "@" << __LINE__ << " : [" << #__VA_ARGS__ << "] = {", print(__VA_ARGS__), std::cerr << "}\n";

constexpr int N = 5010, Mod = 998244353;
int n, siz[N], dep[N], f[N], g[N], dp[N][N], inv[N], ans;
std::vector<int> e[N];

int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = 1ll * res * a % Mod;
		a = 1ll * a * a % Mod, b >>= 1;
	}
	return res;
}

void mod(int& x) {
	if (x >= Mod) x -= Mod;
}

void dfs(int u, int fa) {
	siz[u] = 1, dep[u] = 1;
	if (fa && e[u].size() == 1) return dp[u][1] = 1, void();
	std::vector<int> node;
	int d = 0;
	for (auto& v : e[u]) if (v != fa) dfs(v, u), d = std::max(d, dep[v]), siz[u] += siz[v], node.emplace_back(v);
	dep[u] = d + 1;
	for (int i = 0; i < node.size(); i++) {
		memset(f, 0, sizeof f), f[0] = 1;
		int s = 0;
		for (int j = 0; j < node.size(); j++) if (i != j) {
			s += dep[node[j]];
			for (int k = s; k >= 0; k--) {
				f[k] = 0;
				for (int l = 1; l <= std::min(k, dep[node[j]]); l++) {
					mod(f[k] += 1ll * f[k - l] * dp[node[j]][l] % Mod);
				}
			}
		}
		for (int l = 1; l <= dep[node[i]]; l++) for (int k = 0; k + l <= siz[u]; k++) {
			mod(dp[u][l + 1] += 1ll * dp[node[i]][l] * f[k] % Mod * l % Mod * inv[k + l] % Mod);
			mod(g[node[i]] += 1ll * dp[node[i]][l] * f[k] % Mod * l % Mod * inv[k + l] % Mod);
		}
  		mod(ans += 1ll * (Mod - g[node[i]] + 1) * siz[node[i]] % Mod);
	}
}

void solve() {
	std::cin >> n, ans = 0, memset(g, 0, sizeof g), memset(dp, 0, sizeof dp);
	for (int i = 1; i <= n; i++) e[i].clear();
	for (int i = 1; i <= n; i++) inv[i] = qpow(i, Mod - 2);
	for (int i = 1, u, v; i < n; i++) std::cin >> u >> v, e[u].emplace_back(v), e[v].emplace_back(u);
	dfs(1, 0);
	std::cout << ans << '\n';
}

int main() {
	input(recollector), output(recollector);
	std::cin.tie(nullptr)->sync_with_stdio(false);
	int _ = 1;
	std::cin >> _ >> _;
	while (_--) solve();
	return 0;
}