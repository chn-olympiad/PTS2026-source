#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector <int> vi;
const int mod = 998244353;
void add(int &x, int y) {if ((x += y) >= mod) x -= mod;}
int qpow(int x, int y = mod - 2, int res = 1) {
	while (y) {
		if (y & 1) res = 1ll * res * x % mod;
		x = 1ll * x * x % mod; y >>= 1;
	}
	return res;
}
const int N = 5005;
vi v[N];
int f[N], sz[N], id[N], mx[N], tmp[N], inv[N], p[N][N], pre[N][N], suf[N][N];
void MUL(int *C, int *A, int *B, int lenA, int lenB) {
	for (int i = 1; i <= lenA + lenB; i++) C[i] = 0;
	for (int i = 1; i <= lenA; i++)
		for (int j = 1; j <= lenB; j++)
			add(C[i + j], 1ll * A[i] * B[j] % mod);
}
void getmx(int x, int fa) {
	for (auto y : v[x]) if (y != fa)
		getmx(y, x), mx[x] = max(mx[x], mx[y]);
	++mx[x];
}
void dfs(int x, int fa) {
	sz[x] = 1;
	if (v[x].size() == 1) {
		p[x][1] = 1;
		return;
	}
	int s = 0, sum = 0;
	for (auto y : v[x]) if (y != fa)
		dfs(y, x), sz[x] += sz[y], add(f[x], f[y]), id[++s] = y;
	for (int i = 1; i <= s; i++)
		MUL(pre[i], pre[i - 1], p[id[i]], sum, mx[id[i]]), sum += mx[id[i]];
	sum = 0;
	for (int i = s; i; i--)
		MUL(suf[i], suf[i + 1], p[id[i]], sum, mx[id[i]]), sum += mx[id[i]];
	s = 0;
	if (v[x].size() == 2) {
		for (auto y : v[x]) if (y != fa) {
			for (int i = 1; i <= mx[x]; i++)
				p[x][i] = p[y][i - 1];
			add(f[x], sz[y]);
		}
		return;
	}
	int now = 0;
	for (auto y : v[x]) if (y != fa) { ++s;
		MUL(tmp, pre[s - 1], suf[s + 1], now, sum - now - mx[y]);
		for (int i = 1; i < mx[x]; i++)
			for (int j = 1; j <= sum - mx[y]; j++) {
				int t = 1ll * p[y][i] * i % mod * tmp[j] % mod * inv[i + j] % mod;
				add(p[x][i + 1], t), add(f[x], 1ll * sz[y] * t % mod);
			}
		now += mx[y];
	}
}
void work() {
	int n, x, y, ans = 0;
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		v[i].clear();
	for (int i = 1; i <= n; i++)
		inv[i] = qpow(i);
	memset(f, 0, sizeof f);
	memset(mx, 0, sizeof mx);
	memset(p, 0, sizeof p);
	for (int i = 1; i < n; i++)
		scanf("%d%d", &x, &y),
		v[x].push_back(y),
		v[y].push_back(x);
	v[1].push_back(0);
	getmx(1, 0), dfs(1, 0);
	for (int i = 2; i <= n; i++)
		ans += sz[i];
	printf("%d\n", (ans + mod - f[1]) % mod);
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int _;
	scanf("%*d%d", &_);
	while (_--) work();
	return 0;
}
