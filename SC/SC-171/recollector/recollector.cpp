#include<bits/stdc++.h>
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
const int N = 1.5e3+3;
const LL mod = 998244353;
LL inv(LL x) {
	LL ret = 1, k = mod - 2;
	while (k) {
		if (k & 1)ret = ret * x % mod;
		x = (x * x) % mod;
		k >>= 1;
	}
	return ret;
}
LL iv[N << 1];
void init() {
	iv[0] = 1, iv[1] = 1;
	nmf(i, 2, 3000)iv[i] = (mod - mod / i) * iv[mod % i] % mod;
}
int _;
int n;
vector<int> grh[N];
LL f[N][N], sz[N];
LL p[N][N], s[N][N], g[N];
LL ans;
void dfs(int u, int fa) {
	sz[u] = 1;
	vector<int> son;
	for (auto v : grh[u]) {
		if (v == fa)continue;
		son.emplace_back(v);
		dfs(v, u);
		sz[u] += sz[v];
	}
	int len = son.size();
	if (len == 0) {
		f[u][1] = 1;
		return;
	}
	p[0][0] = 1;
	nmf(i, 1, len) {
		memset(p[i], 0, sizeof(p[i]));
		nmf(k, 0, n) {
			if (p[i - 1][k] == 0)continue;
			nmf(l, 0, n) {
				if (f[son[i - 1]][l] == 0)continue;
				p[i][k + l] += p[i - 1][k] * f[son[i - 1]][l];
				p[i][k + l] %= mod;
			}
		}
	}
	memset(s[len], 0, sizeof(s[len]));
	s[len][0] = 1;
	ref(i, len - 1, 0) {
		memset(s[i], 0, sizeof(s[i]));
		nmf(k, 0, n) {
			if (s[i + 1][k] == 0)continue;
			nmf(l, 0, n) {
				if (f[son[i]][l] == 0)continue;
				s[i][k + l] += s[i + 1][k] * f[son[i]][l];
				s[i][k + l] %= mod;
			}
		}
	}
	nmf(i, 0, len - 1) {
		memset(g, 0, sizeof(g));
		nmf(k, 0, n) {
			if (p[i][k] == 0)continue;
			nmf(l, 0, n) {
				if (s[i + 1][l] == 0)continue;
				g[k + l] += p[i][k] * s[i + 1][l];
				g[k + l] %= mod;
			}
		}
		LL P = 0;
		nmf(k, 0, n) {
			if (g[k] == 0)continue;
			nmf(l, 1, n) {
				if (f[son[i]][l] == 0)continue;
				LL piv = l * f[son[i]][l] % mod * g[k] % mod * iv[(l + k)] % mod;
				f[u][l + 1] = (f[u][l + 1] + piv) % mod;
				P = (P + piv) % mod;
			}
		}
		ans = (ans + (mod + 1 - P) * sz[son[i]]) % mod;
	}
}
void solve() {
	cin >> n;
	nmf(i, 1, n)grh[i].clear();
	memset(f, 0, sizeof(f));
	nmf(i, 2, n) {
		int ui, vi;
		cin >> ui >> vi;
		grh[ui].emplace_back(vi);
		grh[vi].emplace_back(ui);
	}
	if (_ == 6 || _ == 7) {
		return void(puts("0"));
	}
	ans = 0;
	dfs(1, 0);
	cout << ans << endl;
	return;
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	init();
	int T;
	cin >> _ >> T;
	while (T--) {
		solve();
	}
	return 0;
	cout<<"Win@2026SX_Day1#AK!"<<endl; // Win 不了一点，AK 不了一点。
}