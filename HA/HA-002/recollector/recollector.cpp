
// recollector

#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const int mod = 998244353;
const int N = 5010;

ll ksm(ll x, ll y) {
	ll z = 1;
	while (y) {
		if (y & 1)
			z *= x, z %= mod;
		x *= x, x %= mod, y >>= 1;
	}
	return z;
}

int n, anc[N];
ll l[N], p[N], f[N], q[N];
vector<int> edges[N];

void up(int x, int fa) {
	ll sum = 0;
	anc[x] = fa;
	for (auto y : edges[x])
		if (y != fa) {
			up(y, x);
			sum += l[y], sum %= mod;
		}
	l[x] = 1;
	for (auto y : edges[x]) 
		if (y != fa) {
			p[y] = l[y] * ksm(sum, mod - 2) % mod;
			q[y] = (sum - l[y] + mod) % mod * ksm(sum, mod - 2) % mod;
			l[x] += l[y] * p[y] % mod;
			l[x] %= mod; 
		}
}

void down(int x) {
	if (x == 1) f[x] = 0;
	else 
		f[x] = (f[anc[x]] * p[x] % mod + (f[anc[x]] + 1) * q[x] % mod) % mod;
	for (auto y : edges[x])
		if (y != anc[x]) 
			down(y);
} 

void solve() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		edges[i].clear();
	for (int i = 1; i < n; i++) {
		int x, y;
		scanf("%d%d", &x, &y);
		edges[x].push_back(y);
		edges[y].push_back(x);
	}
	p[1] = 1;
	up(1, 0);
	down(1);
	ll ans = 0;
	for (int i = 1; i <= n; i++)
		ans = (ans + f[i]) % mod;
	printf("%lld\n", ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int exam, test;
	scanf("%d%d", &exam, &test);
	for (; test--; )
		solve();
	return 0;
} 
