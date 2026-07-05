#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define sz(a) (int)(a.size())
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}
template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}

const int kMod = 998244353;

inline void add(int &x, int y) {
	x += y;
	if (x >= kMod) x -= kMod;
}
inline void sub(int &x, int y) {
	x -= y;
	if (x < 0) x += kMod;
}
int getPow(int x, int y = kMod - 2) {
	int mul = 1;
	while (y) {
		if (y & 1) {
			mul = (ll)mul * x % kMod;
		}
		x = (ll)x * x % kMod;
		y >>= 1;
	}
	return mul;
}

const int kN = 5005;

int C, T;

int n;

vector<int> G[kN];

int inv[kN];

int f[kN][kN], max_len[kN];
int ans[kN];
int tot_ans;

void init() {
	L(i, 1, n) {
		G[i].clear();
	}
	mem(f, 0);
	mem(max_len, 0);
	mem(ans, 0);
	tot_ans = 0;
}

int mul[kN], mul_len;
lll tmp[kN];
int mul2[kN];
int mul3[kN], mul3_len;

void dfs1(int x, int fa) {
	if (sz(G[x]) - (bool)(fa) == 0) {
		f[x][1] = 1, max_len[x] = 1;
		return;
	}
	for (auto y : G[x]) {
		if (y == fa) continue;
		dfs1(y, x);
	}
	mem(mul, 0), mul_len = 0;
	mul[0] = 1;
	for (auto z : G[x]) {
		if (z == fa) continue;
		R(i, mul_len, 0) {
			L(j, 1, max_len[z]) {
				add(mul[i + j], (ll)mul[i] * f[z][j] % kMod);
			}
			mul[i] = 0;
		}
		mul_len += max_len[z];
	}
	while (!mul[mul_len]) --mul_len;
	/*
	cerr << "mul " << x << '\n';
	L(i, 0, mul_len) {
		cerr << mul[i] << ' ';
	}
	cerr << '\n';
	*/
	for (auto y : G[x]) {
		if (y == fa) continue;
		/*
		for (auto z : G[x]) {
			if (z == fa || z == y) continue;
			R(i, mul_len, 0) {
				L(j, 1, max_len[z]) {
					add(mul[i + j], (ll)mul[i] * f[z][j] % kMod);
				}
				mul[i] = 0;
			}
			mul_len += max_len[z];
		}
		*/
		
		
		
		L(i, 0, mul_len) mul2[i] = mul[i];
		mem(mul3, 0), mul3_len = mul_len - max_len[y];
		int tmp = getPow(f[y][max_len[y]]);
		R(i, mul_len, max_len[y]) {
			mul3[i - max_len[y]] = (ll)mul[i] * tmp % kMod;
			L(j, 1, max_len[y]) {
				sub(mul[i - max_len[y] + j], (ll)mul3[i - max_len[y]] * f[y][j] % kMod);
			}
		}
		/*
		cerr << "? " << x << ' ' << y << '\n';
		L(i, 0, mul3_len) {
			cerr << mul3[i] << ' ';
		}
		cerr << '\n';
		*/
		L(i, 0, mul_len) mul[i] = mul2[i];
		lll s_ans = 0;
		L(i, 1, max_len[y]) {
			lll s = 0;
			L(j, 0, mul3_len) {
				s += (ll)f[y][i] * mul3[j] % kMod * i % kMod * inv[i + j];
				// add(f[x][i + 1], (ll)f[y][i] * mul3[j] % kMod * i % kMod * inv[i + j] % kMod);
				s_ans += (ll)f[y][i] * mul3[j] % kMod * j % kMod * inv[i + j];
				// add(ans[y], (ll)f[y][i] * mul3[j] % kMod * j % kMod * inv[i + j] % kMod);
			}
			add(f[x][i + 1], s % kMod);
		}
		add(ans[y], s_ans % kMod);
	}
	L(i, 1, n) {
		if (f[x][i]) max_len[x] = i;
	}
	/*
	cerr << "f : " << x << '\n';
	L(i, 1, max_len[x]) {
		cerr << i << ' ' << f[x][i] << '\n';
	}
	*/
}

void dfs2(int x, int fa) {
	add(tot_ans, ans[x]);
	for (auto y : G[x]) {
		if (y == fa) continue;
		add(ans[y], ans[x]);
		dfs2(y, x);
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);

	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	cin >> C >> T;
	while (T--) {
		init();
		cin >> n;
		L(i, 1, n - 1) {
			int u, v;
			cin >> u >> v;
			G[u].epb(v), G[v].epb(u);
		}
		L(i, 1, n) {
			inv[i] = getPow(i);
		}
		dfs1(1, 0);
		dfs2(1, 0);
		cout << tot_ans << '\n';
	}
	return 0;
}
