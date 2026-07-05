#include <bits/stdc++.h>
#define mod 998244353
using namespace std;
typedef long long ll;
const int N = 5005;vector<int> to[N];
int t, n, iv[N], sz[N], h[N], ans;
inline void add(int& x, int y){x += y;if (x >= mod) x -= mod;}
inline void mul(int& x, int y){x = 1ll * x * y % mod;}
int qpow(int bse, int p){int ans = 1;for (;p;p >>= 1, mul(bse, bse)) if (p & 1) mul(ans, bse);return ans;}
struct Poly{int n, a[N];
	inline void init(int x){n = x, memset(a, 0, n + 1 << 2);}
	inline void operator*=(Poly b){
		for (int j = 1;j <= b.n;j ++) a[n + j] = 0;
		for (int i = n;i >= 0;i --){
			for (int j = 1;j <= b.n;j ++)
			add(a[i + j], 1ll * a[i] * b.a[j] % mod);
			mul(a[i], b.a[0]);
		}n += b.n;
	}
	inline void operator/=(Poly b){
		int p = 0;while (p <= b.n && !b.a[p]) p ++;
		if (p){
			rotate(b.a, b.a + p, b.a + b.n + 1), b.n -= p;
			rotate(a, a + p, a + n + 1), n -= p;
		}
		int iv = qpow(b.a[0], mod - 2);
		for (int i = 0;i <= n;i ++){
			mul(a[i], iv);
			for (int j = 1;j <= b.n;j ++)
			add(a[i + j], mod - 1ll * a[i] * b.a[j] % mod);
		}n -= b.n;
	}
}f[N];
void dp(int u, int fa){int ws = 0;sz[u] = 1;
	for (int v : to[u]) if (v != fa){
		dp(v, u), sz[u] += sz[v];
		if (h[v] > h[ws]) ws = v;
	}h[u] = h[ws] + 1, f[u].init(h[u]), add(ans, sz[u]);
	if (!ws){f[u].a[1] = 1;return;}
	Poly F;F.init(0), F.a[0] = 1;
	for (int v : to[u]) if (v != fa && v != ws) F *= f[v];
	for (int i = 1, tp;i <= h[ws];i ++)
	for (int j = 0;j <= F.n;j ++) if (F.a[j])
	tp = 1ll * i * iv[i + j] % mod * F.a[j] % mod * f[ws].a[i] % mod,
	add(f[u].a[i + 1], tp), add(ans, mod - 1ll * sz[ws] * tp % mod);
	F *= f[ws];
	for (int v : to[u]) if (v != fa && v != ws){
		F /= f[v];
		for (int i = 1, tp;i <= h[v];i ++)
		for (int j = 0;j <= F.n;j ++) if (F.a[j])
		tp = 1ll * i * iv[i + j] % mod * F.a[j] % mod * f[v].a[i] % mod,
		add(f[u].a[i + 1], tp), add(ans, mod - 1ll * sz[v] * tp % mod);
		F *= f[v];
	}
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> t, cin >> t, n = N - 5, iv[1] = 1;
	for (int i = 2;i <= n;i ++) mul(iv[i] = iv[mod % i], mod - mod / i);
	while (t --){cin >> n;
		for (int i = 1;i <= n;i ++) to[i].clear();
		memset(sz, 0, n + 1 << 2), memset(f, 0, sizeof(f));
		for (int u, v, i = n - 1;i --;)
		cin >> u >> v, to[u].push_back(v), to[v].push_back(u);
		ans = mod - n, dp(1, 0), cout << ans << '\n';
	}
}
