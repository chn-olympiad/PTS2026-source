#include <bits/stdc++.h>
auto ckmin = [](auto& lhs, const auto& rhs) {
	return rhs < lhs ? lhs = rhs, true : false;
};
auto ckmax = [](auto& lhs, const auto& rhs) {
	return lhs < rhs ? lhs = rhs, true : false;
};
auto binarySearch = [](auto lo, auto up, auto&& pred) {
	lo--, up++;
	while (lo + 1 < up) {
		auto mid = (lo + up) >> 1;
		(pred(mid) ? up : lo) = mid;
	}
	return up;
};
#define F(i, j, k) for (int i = (j); i <= (k); i++)
#define DF(i, j, k) for (int i = (j); i >= (k); i--)
#define fir(i, j, k) for (int i = (j); i < (k); i++)
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using uint = unsigned;
using lf = double;
using i128 = __int128_t;
using u128 = unsigned __int128_t;
using vi = vector<int>;
using pii = pair<int, int>;
#define vla vector
#define pb emplace_back
#define all(x) begin(x), end(x)
#define all1(x) begin(x) + 1, end(x)
#define Range(x, l, r) begin(x) + l, begin(x) + r + 1
#define sz(x) int(x.size())
template <typename T1, typename T2>
ostream& operator << (ostream& os, pair<T1, T2> t) {
	return os << "(" << t.first << ", " << t.second << ")";
}
template <typename T>
ostream& operator << (ostream& os, vla<T> a) {
	os << "{";
	for (int i = 0; i < sz(a); i++) {
		if (i) os << ", ";
		os << a[i];
	} return os << "}";
}
#ifdef LOCAL
void debugg(auto&& ... x) {
	int tot = 0;
	((cerr << ((tot++) ? ", " : "") << x), ...);
}
#define debug(...) cerr << "#" << __LINE__ << ": {", debugg(#__VA_ARGS__), cerr << "} = {", debugg(__VA_ARGS__), cerr << "}\n"
#else
#define debug(...) void(0)
#endif
constexpr uint mod = 998244353;
struct modint {
	uint v;
	modint(uint x = 0) {
		v = x;
	}
	friend modint operator + (modint l, modint r) {
		return modint(l.v + r.v >= mod ? l.v + r.v - mod : l.v + r.v);
	}
	friend modint operator - (modint l, modint r) {
		return modint(l.v < r.v ? l.v - r.v + mod : l.v - r.v);
	}
	friend modint operator * (modint l, modint r) {
		return modint(static_cast<uint>(1uLL * l.v * r.v % mod));
	}
	void operator += (modint x) {
		*this = *this + x;
	}
	void operator -= (modint x) {
		*this = *this - x;
	}
	void operator *= (modint x) {
		*this = *this * x;
	}
	explicit operator bool() {
		return v;
	}
	friend ostream& operator << (ostream& os, modint t) {
		return os << t.v;
	}
	friend bool operator == (modint l, modint r) {
		return l.v == r.v;
	}
	friend bool operator != (modint l, modint r) {
		return l.v != r.v;
	}
};
modint power(modint base, i64 n = mod - 2) {
	modint res = 1;
	while (n) {
		if (n & 1) res = res * base;
		base = base * base;
		n /= 2;
	}
	return res;
}
constexpr int MAXN = 5e3 + 10;
vi adj[MAXN];
int n;
modint dp[MAXN][MAXN], tmp[MAXN], h[MAXN], dp2[MAXN];
int mx_dep[MAXN], sz[MAXN];
modint inv[MAXN << 1];
modint pr[MAXN];
void dfs(int u, int fa) {
	fir (i, 0, sz(adj[u])) {
		if (adj[u][i] == fa) {
			adj[u].erase(adj[u].begin() + i);
			break;
		}
	}
	mx_dep[u] = 1;
	sz[u] = 1;
	dp[u][0] = 1;
	int cur_sum = 0;
	if (adj[u].empty()) {
		dp[u][0] = 0;
		dp[u][1] = 1;
		return;
	}
	for (int v : adj[u]) {
		dfs(v, u);
		F (j, 0, cur_sum + mx_dep[v]) {
			tmp[j] = 0;
		}
		F (j, 0, cur_sum) {
			F (k, 0, mx_dep[v]) {
				tmp[j + k] += dp[u][j] * dp[v][k];
			}
		}
		cur_sum += mx_dep[v];
		F (j, 0, cur_sum) dp[u][j] = tmp[j];
		ckmax(mx_dep[u], mx_dep[v] + 1);
		sz[u] += sz[v];
	}
	F (i, 0, mx_dep[u]) h[i] = 0;
	for (int v : adj[u]) {
		F (i, 0, cur_sum) tmp[i] = dp[u][i], dp2[i] = 0;
		F (j, 0, cur_sum - mx_dep[v]) {
			F (k, j, min(j + mx_dep[v], cur_sum)) {
				if (dp[v][k - j]) {
					dp2[j] = tmp[k] * power(dp[v][k - j]);
					break;
				}
			}
			F (k, j, min(j + mx_dep[v], cur_sum)) {
				tmp[k] -= dp2[j] * dp[v][k - j];
			}
		}
		F (k, 0, cur_sum - mx_dep[v]) {
			F (j, 0, mx_dep[v]) {
				modint prob = dp2[k] * dp[v][j];
				modint prob2 = j * inv[j + k];
				h[j + 1] += prob * prob2;
				pr[v] += prob * prob2; // zhongerzi de gailv!!
			}
		}
	}
	F (i, 0, mx_dep[u]) {
		dp[u][i] = h[i];
	}
}
void solve() {
	cin >> n;
	F (i, 1, n) adj[i].clear();
	F (i, 1, n) pr[i] = 0;
	F (i, 2, n) {
		int u, v; cin >> u >> v;
		adj[u].pb(v); adj[v].pb(u);
	}
	dfs(1, 0);
	modint ans = 0;
	F (i, 2, n) {
		ans += sz[i] * (1 - pr[i]);
	}
	cout << ans << "\n";
}
int main() {
	freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	F (i, 1, (MAXN << 1) - 1) inv[i] = power(i);
	// modint res = 9 * power(20) * 5 + 3 * power(4) * 1 + 3 * power(4) * 1 + power(2) * 2 + 11 * power(20) * 2;
	// debug(res);
	// exit(0);
	int c, T; cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}