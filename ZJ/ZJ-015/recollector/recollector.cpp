#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;

inline namespace MyIO {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

inline namespace Base {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr int fn = 5010;
constexpr int N = fn + 10;

int tp;

namespace {
	constexpr ll MO = 998244353;
	constexpr inline ll moa(ll x) { return (x >= MO ? x - MO : x); }
	constexpr inline ll moi(ll x) { return (x < 0 ? x + MO : x); }
	constexpr inline ll mo(ll x) { return moi(x % MO); }
	constexpr inline ll& Moa(ll &x) { return x = moa(x); }
	constexpr inline ll& Moi(ll &x) { return x = moi(x); }
	constexpr inline ll& Mo(ll &x) { return x = mo(x); }
	constexpr inline ll qpow(ll x, ll y) {
		Mo(x); ll k = 1;
		for (; y; y >>= 1) {
			if (y & 1) (k *= x) %= MO;
			(x *= x) %= MO;
		}
		return k;
	}
	constexpr inline ll get_inv(ll x) { return qpow(x, MO - 2); }
}
namespace {
	ll jc[N], ji[N], inv[N];
	void init_inv() {
		jc[0] = 1;
		for (int i = 1; i <= fn; ++i) jc[i] = jc[i - 1] * i % MO;
		ji[fn] = get_inv(jc[fn]);
		for (int i = fn; i >= 1; --i) ji[i - 1] = ji[i] * i % MO;
		inv[0] = 1;
		for (int i = 1; i <= fn; ++i) inv[i] = jc[i - 1] * ji[i] % MO;
		return;
	}
}

int n; vector<int> E[N];

int sz[N], hei[N];
void dfs_pre(int x) {
	sz[x] = 1, hei[x] = 1;
	for (int v : E[x]) {
		E[v].erase(find(E[v].begin(), E[v].end(), x));
		dfs_pre(v);
		sz[x] += sz[v];
		Max(hei[x], hei[v] + 1);
	}
	return;
}

ll dp[N][N];
ll ans;

namespace Sub1 {
	int prf_s[N], suf_s[N];
	ll prf[N][N], suf[N][N];
	vector<int> has_val[N];
	void dfs(int x) {
		for (int i = 0; i <= n; ++i) dp[x][i] = 0;
		has_val[x].clear();
		if (E[x].empty()) {
			dp[x][1] = 1;
			has_val[x].push_back(1);
			return;
		}

		for (int v : E[x]) dfs(v);

		// cerr bug(x) << endl;
		int sa = 0;
		for (int v : E[x]) sa += hei[v];

		int id;
		for (id = 0; id <= siz(E[x]) + 1; ++id) for (int i = 0; i <= sa; ++i) prf[id][i] = suf[id][i] = 0;
		prf[0][0] = 1;
		prf_s[0] = 0;
		for (int id = 1; id <= siz(E[x]); ++id) {
			int v = E[x][id - 1];
			for (int i = 0; i <= prf_s[id - 1]; ++i) if (prf[id - 1][i]) {
				// for (int j = 1; j <= hei[v]; ++j) {
				for (int j : has_val[v]) {
					(prf[id][i + j] += prf[id - 1][i] * dp[v][j]) %= MO;
				}
			}
			prf_s[id] = prf_s[id - 1] + hei[v];
		}

		suf[siz(E[x]) + 1][0] = 1;
		suf_s[siz(E[x]) + 1] = 0;
		for (int id = siz(E[x]); id >= 1; --id) {
			int v = E[x][id - 1];
			for (int i = 0; i <= suf_s[id + 1]; ++i) if (suf[id + 1][i]) {
				// for (int j = 1; j <= hei[v]; ++j) {
				for (int j : has_val[v]) {
					(suf[id][i + j] += suf[id + 1][i] * dp[v][j]) %= MO;
				}
			}
			suf_s[id] = suf_s[id + 1] + hei[v];
		}

		for (int id = 1; id <= siz(E[x]); ++id) {
			int v = E[x][id - 1];
			for (int i = 0; i <= prf_s[id - 1]; ++i) if (prf[id - 1][i]) {
				for (int j = 0; j <= suf_s[id + 1]; ++j) if (suf[id + 1][j]) {
					ll vv = prf[id - 1][i] * suf[id + 1][j] % MO;
					// for (int k = 1; k <= hei[v]; ++k) {
					ll sum = 0;
					for (int k : has_val[v]) {
						ll val = vv * dp[v][k] % MO * ll(k) % MO * inv[i + j + k] % MO;
						Moa(dp[x][k + 1] += val);
						Moa(sum += val);
					}
					(ans += sum * sz[v]) %= MO;
				}
			}
		}

		for (int i = 1; i <= n; ++i) if (dp[x][i]) has_val[x].push_back(i);
		return;
	}
	void doit() {
		dfs(1);
		return;
	}
} // namespace Sub1

void solve_tc() {
	n = rd();
	for (int x = 1; x <= n; ++x) E[x].clear();
	for (int i = 1; i < n; ++i) {
		int u = rd(), v = rd();
		E[u].push_back(v), E[v].push_back(u);
	}

	dfs_pre(1);
	ans = 0;

	Sub1::doit();
	ans = moi(-ans);
	for (int x = 1; x <= n; ++x) Mo(ans += sz[x] - 1);
	Mo(ans);
	wrln(ans);
	return;
}
void NamespaceMain() {
	init_inv();

	tp = rd(); int T = rd();
	while (T--) solve_tc();
	return;
}
}
int main() {
	ignore = freopen("recollector.in", "r", stdin);
	ignore = freopen("recollector.out", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}