#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;

int c, t, n;
bool flag;
int dep[N], sz[N], f[N][N];
vector<int> tr[N];

int fastPow(int a, int b)
{
	int res = 1;
	while (b)
	{
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

void dfs(int u, int fa)
{
	sz[u] = dep[u] = 1;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs(v, u);
		dep[u] = max(dep[u], dep[v] + 1);
		sz[u] += sz[v];
	}
}

/*
void dfs2(int u, int fa)
{
	int sum = 0;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs2(v, u);
		sum += dep[v];
	}
	for (int v : tr[u])
	{
		if (v == fa) continue;
		ans = (ans + (dep[v] * fastPow(sum, mod - 2) % mod) * sz[v] % mod) % mod;
		printf("lol:%lld %lld %lld %lld %lld\n", v, dep[v], sum, fastPow(sum, mod - 2), sz[v]);	
	}
}
*/

void dfs2(int u, int fa)
{
	int sum = 0;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		sum += dep[v];
	}
	int now = fastPow(sum, mod - 2);
	for (int v : tr[u])
	{
		if (v == fa) continue;
		int prob = dep[v] * now % mod, prob2 = (sum - dep[v]) * now % mod;
		for (int i = 1; i <= n; i++)
		{
			f[v][i] = ((prob * f[u][i] % mod) + (prob2 * f[u][i - 1] % mod)) % mod;
		}
		dfs2(v, u);
	}
}

void init(int x)
{
	for (int i = 1; i <= x; i++)
	{
		tr[i].clear();
		dep[i] = sz[i] = 0;
		for (int j = 0; j <= x; j++)
			f[i][j] = 0;
	}
}

void solve()
{
	scanf("%lld", &n);
	flag = 1;
	for (int i = 1, u, v; i < n; i++)
	{
		scanf("%lld%lld", &u, &v);
		tr[u].push_back(v);
		tr[v].push_back(u);
		if (u != i || v != i + 1) flag = 0;
	}
	if (flag)
	{
		printf("0\n");
		init(n);
		return;
	}
	dfs(1, 0);
	f[1][0] = 1;
	dfs2(1, 0);
	int ans = 0;
	for (int i = 1; i <= n; i++)
	{
		for (int j = 0; j <= n; j++)
		{
			ans = (ans + f[i][j] * j) % mod;
		}
	}
	printf("%lld\n", ans);
	init(n);
}

signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%lld%lld", &c, &t);
	while (t--) solve();
	return 0;
}
/*
damn it.
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;

int gcd(int x, int y)
{
	if (y == 0) return x;
	return gcd(y, x % y);
}

int lcm(int x, int y)
{
	return x * y / gcd(x, y);
}

struct frac
{
	int a, b;
	void print()
	{
		printf("%lld/%lld\n", a, b);
	}
	void change()
	{
		int x = gcd(a, b);
		a /= x, b /= x;
	}
	frac operator*(const frac &rhs)const
	{
		int nowa = a * rhs.a, nowb = b * rhs.b;
		frac res = {nowa, nowb};
		res.change();
		return res;
	}
	frac operator+(const frac &rhs)const
	{
		int x = lcm(b, rhs.b);
		int now = a * (x / b) + rhs.a * (x / rhs.b);
		frac res = {now, x};
		return res;
	}
} dist[N], prob[N], prob2[N];

int c, t, n, ans;
int sz[N];
vector<int> tr[N];

int fastPow(int a, int b)
{
	int res = 1;
	while (b)
	{
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

void dfs(int u, int fa)
{
	sz[u] = 1;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}

void dfs2(int u, int fa)
{	
	frac sum = (frac){0, 1};
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs2(v, u);
		sum = sum + dist[v];
	}
	sum.print();
	frac tmp = (frac){sum.b, sum.a};
	for (int v : tr[u])
	{
		if (v == fa) continue;
		frac tmpd = (frac){-dist[v].a, dist[v].b};
		prob[v] = dist[v] * tmp, prob2[v] = (sum + tmpd) * tmp;
		prob[v].change(), prob2[v].change();
		dist[u] = dist[u] + (dist[v] * prob[v]);
		dist[u].change();
		cout<<"dist:"<<u<<" ";
		dist[u].print();
	}
	frac st = {1, 1};
	dist[u] = dist[u] + st;
}

void dfs3(int u, int fa)
{
	for (int v : tr[u])
	{
		if (v == fa) continue;
		ans = (ans + ((prob2[v].a * fastPow(prob2[v].b, mod - 2) % mod) * sz[v]) % mod);
		dfs3(v, u);
	}
}

void init(int x)
{
	for (int i = 1; i <= x; i++)
	{
		tr[i].clear();
		sz[i] = 0, prob[i] = prob2[i] = (frac){0, 1};
	}
}

void solve()
{
	scanf("%lld", &n);
	for (int i = 1, u, v; i < n; i++)
	{
		scanf("%lld%lld", &u, &v);
		tr[u].push_back(v);
		tr[v].push_back(u);
	}
	dfs(1, 0);
	dfs2(1, 0);
	ans = 0;
	dfs3(1, 0);
	printf("%lld\n", ans);
	init(n);
}

signed main()
{
//	freopen("recollector.in", "r", stdin);
//	freopen("recollector.out", "w", stdout);
	scanf("%lld%lld", &c, &t);
	while (t--) solve();
	return 0;
}
ver 2 without fractions:
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;

int c, t, n, ans;
int sz[N], dist[N], prob[N], prob2[N];
vector<int> tr[N];

int fastPow(int a, int b)
{
	int res = 1;
	while (b)
	{
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

void dfs(int u, int fa)
{
	sz[u] = 1;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}

void dfs2(int u, int fa)
{
	int sum = 0;
	for (int v : tr[u])
	{
		if (v == fa) continue;
		dfs2(v, u);
		sum += dist[v];
	}
	cout<<sum<<endl;
	int now = fastPow(sum, mod - 2);
	for (int v : tr[u])
	{
		if (v == fa) continue;
		prob[v] = dist[v] * now % mod, prob2[v] = (sum - dist[v]) * now % mod;
		dist[u] = (dist[u] + dist[v] * prob[v]) % mod;
	}
	dist[u]++;
}

void dfs3(int u, int fa)
{
	for (int v : tr[u])
	{
		if (v == fa) continue;
		ans = (ans + prob2[v] * sz[v]) % mod;
		cout<<"haha:"<<v<<" "<<dist[v]<<" "<<prob2[v]<<" "<<sz[v]<<endl;
		dfs3(v, u);
	}
}

void init(int x)
{
	for (int i = 1; i <= x; i++)
	{
		tr[i].clear();
		sz[i] = prob[i] = prob2[i] = 0;
	}
}

void solve()
{
	scanf("%lld", &n);
	for (int i = 1, u, v; i < n; i++)
	{
		scanf("%lld%lld", &u, &v);
		tr[u].push_back(v);
		tr[v].push_back(u);
	}
	dfs(1, 0);
	dfs2(1, 0);
	ans = 0;
	dfs3(1, 0);
	printf("%lld\n", ans);
	init(n);
}

signed main()
{
//	freopen("recollector.in", "r", stdin);
//	freopen("recollector.out", "w", stdout);
	scanf("%lld%lld", &c, &t);
	while (t--) solve();
	return 0;
}
Jesus it's hard
*/