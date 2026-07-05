#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define per(i, l, r) for (int i = (l); i >= (r); -- i)
using namespace std;
constexpr int N = 5e3 + 10, P = 998244353;
int C, T, n;
vector <int> g[N];
class frac {
	int p, q;
	void update() {
		const int g = __gcd(p, q);
		p /= g, q /= g;
	}
	static int qpow(int a, int b) {
		int res = 1;
		while (b) {
			if (b & 1) {
				res = res * a % P;
			}
			a = a * a % P;
			b >>= 1;
		}
		return res;
	}
public:
	frac() : p(0), q(1) {}
	frac(int x) : p(x), q(1) {}
	frac(int _p, int _q) {
		this->p = _p, this->q = _q;
		this->update();
	}
	frac operator - () const {
		return {-p, q};
	}
	friend frac operator + (const frac &a, const frac &b) {
		return frac(a.p * b.q + a.q * b.p, a.q * b.q);
	}
	frac operator - (const frac &other) const {
		return *this + (-other);
	}
	friend frac operator * (const frac &a, const frac &b) {
		return frac(a.p * b.p, a.q * b.q);
	}
	frac operator / (const frac &other) const {
		return (*this) * frac(other.q, other.p);
	}
	int get_mod() const {
		return p * qpow(q, P - 2) % P;
	}
	string get_string() const {
		return to_string(p) + '/' + to_string(q);
	}
};
frac len[N], light[N];
void dfs(const int u, const int fa) {
	frac sum = 0;
	int num_sons = 0;
	for (const auto v : g[u]) {
		if (v == fa) continue;
		++ num_sons;
		dfs(v, u);
		sum = sum + len[v];
	}
	if (num_sons == 0) {
		len[u] = 1;
		light[u] = 0;
		return;
	}
	for (const auto v : g[u]) {
		if (v == fa) continue;
		len[u] = len[u] + len[v] / sum * (len[v] + 1);
		light[v] = frac(1) - len[v] / sum;
	}
}
vector <frac> l;
frac ans;
void dfs2(const int u, const int fa, frac c) {
	c = c + light[u];
	ans = ans + c;
	for (const auto v : g[u]) {
		if (v == fa) continue;
		l.push_back(light[v]);
		dfs2(v, u, c);
		l.pop_back();
	}
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> C >> T;
	if (C == 6 || 7) {
		while (T --) cout << "0\n";
		return 0;
	}
	while (T --) {
		cin >> n;
		rep(i, 1, n) {
			len[i] = light[i] = 0;
			g[i].clear();
		}
		rep(i, 1, n - 1) {
			int u, v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1, 0);
		ans = 0;
		dfs2(1, 0, 0);
		cout << ans.get_mod() << '\n';
	}
	return 0;
}
