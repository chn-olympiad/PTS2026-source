#include <bits/stdc++.h>
typedef long long LL;

char buf[1 << 20], *p1 = 0, *p2 = 0;
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), (p1 == p2)) ? 0 : (*p1++))
int read()
{
	int s = 0; int f = 1, c = getchar();
	for (; !isdigit(c); c = getchar()) f ^= (c == '-');
	for (; isdigit(c); c = getchar()) s = s * 10 + (c ^ 48);
	return f ? s : -s;
}
template<typename T> 
void write(T x, char end = '\n')
{
	if (x < 0) x = -x, putchar('-');
	static int d[100]; int cur = 0;
	do { d[++cur] = x % 10; } while (x /= 10);
	while (cur) putchar(48 ^ d[cur--]);
	putchar(end);
}

const int inf = 0x3f3f3f3f;
const LL INF =  0x3f3f3f3f3f3f3f3fll;
template<typename T> 
void Fmax(T &x, T y){ if (x < y) x = y; }
template<typename T> 
void Fmin(T &x, T y){ if (y < x) x = y; }

const int MOD = 998244353;
void Fplus(int &x, int y){ if ((x += y) >= MOD) x -= MOD; }
void Fminus(int &x, int y){ if ((x -= y) < 0) x += MOD; }
int fplus(int x, int y){ return ((x += y) >= MOD) ? x - MOD : x; }
int fminus(int x, int y){ return ((x -= y) < 0) ? x + MOD : x; }
int fpow(int x, int y = MOD - 2)
{
	int res = 1;
	for (; y; y >>= 1, x = (LL)x * x % MOD)
		if (y & 1) res = (LL)res * x % MOD;
	return res;
}
const int MAXN = 5005;
int Tid, Tcnt;
int n, siz[MAXN], ans, inv[MAXN];
int f[MAXN][MAXN], sum[MAXN], finv[MAXN];
std::vector<int> e[MAXN];
void getInv(int f[], int inv[], int m)
{
	static int tmp[MAXN];
	int cur = 1;
	for (int i = 1; i <= m; i++)
		if (f[i]) tmp[i] = cur, cur = (LL)cur * f[i] % MOD;
	cur = fpow(cur);
	for (int i = m; i; i--)
		if (f[i]) inv[i] = (LL)cur * tmp[i] % MOD, cur = (LL)cur * f[i] % MOD;
}
void dfs(int x, int fat)
{
	bool leaf = true;
	for (int y : e[x]) if (y != fat) dfs(y, x), leaf = false;
	memset(f[x], 0, (n + 1) << 2);
	if (leaf) return siz[x] = 1, f[x][1] = 1, void();
	siz[x] = 0;
	memset(sum, 0, (n + 1) << 2), sum[0] = 1;
	static int tmp[MAXN], g[MAXN];
	for (int y : e[x]) if (y != fat)
	{
		memcpy(tmp, sum, (siz[x] + 1) << 2);
		memset(sum, 0, (siz[x] + 1) << 2);
		for (int i = 0; i <= siz[x]; i++)
			for (int j = 1; j <= siz[y]; j++)
				sum[i + j] = (sum[i + j] + (LL)tmp[i] * f[y][j]) % MOD;
		siz[x] += siz[y];
	}
	for (int y : e[x]) if (y != fat)
	{
		int m = siz[x] - siz[y];
		getInv(f[y], finv, siz[y]);
		memcpy(tmp, sum, (siz[x] + 1) << 2);
		for (int i = m; i >= 0; i--)
		{
			bool calced = false;
			for (int j = siz[y]; j; j--) if (f[y][j])
			{
				if (!calced) g[i] = (LL)tmp[i + j] * finv[j] % MOD, calced = true;
				else Fminus(tmp[i + j], (LL)g[i] * f[y][j] % MOD);
			}
		}
//		memset(tmp, 0, (siz[x] + 1) << 2);
//		for (int i = 1; i <= siz[y]; i++)
//			for (int j = 0; j <= m; j++)
//				Fplus(tmp[i + j], (LL)f[y][i] * g[j] % MOD);
//		for (int i = 1; i <= siz[x]; i++) assert(tmp[i] == sum[i]);
		for (int i = 1; i <= siz[y]; i++) if (f[y][i])
		{
			int P = 0;
			for (int s = 0; s <= m; s++)
				Fplus(P, (LL)g[s] * inv[s + i] % MOD);
			P = (LL)P * f[y][i] % MOD * i % MOD;
			Fplus(f[x][i + 1], P);
			Fminus(ans, (LL)P * siz[y] % MOD);
		}
	}
	siz[x]++;
}
void mian()
{
	n = read();
	inv[1] = 1;
	for (int i = 2; i <= n; i++)
		inv[i] = MOD - (LL)MOD / i * inv[MOD % i] % MOD; 
	for (int i = 1; i < n; i++)
	{
		int u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	}
	ans = 0, dfs(1, 0);
	for (int i = 2; i <= n; i++) Fplus(ans, siz[i]);
	write(ans);
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (Tid = read(), Tcnt = read(); Tcnt--; )
	{
		mian();
		for (int i = 1; i <= n; i++) e[i].clear();
	}
	return 0;
}
