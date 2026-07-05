#include <iostream>
#include <algorithm>
using namespace std;

typedef long long LL;
constexpr LL MOD = 998244353;
constexpr int MAXN = 5005;
int n;

LL qpow(LL x, LL y)
{
	LL res = 1;
	while (y)
	{
		if (y & 1) (res *= x) %= MOD;
		(x *= x) %= MOD, y >>= 1;
	}
	return res;
}
inline LL inv(LL x) { return qpow(x, MOD - 2); }

struct Allan{
	int to, nxt;
}edge[MAXN * 2];
int idx, head[MAXN];
inline void add(int x, int y)
{
	edge[++idx] = {y, head[x]};
	head[x] = idx;
	return;
}

int sz[MAXN];
LL p[MAXN][MAXN], f[MAXN][MAXN];
void DFS(int x, int fa)
{
	sz[x] = 1;
	bool is_leaf = true;
	for (int i = head[x]; i; i = edge[i].nxt)
	{
		int y = edge[i].to;
		if (y == fa) continue;
		DFS(y, x);
		sz[x] += sz[y];
		if (is_leaf)
		{
			for (int s = 1; s <= sz[x]; s++)
				p[x][s] = f[y][s];
			is_leaf = false;
			continue;
		}
		for (int s = sz[x]; s >= 1; s--)
		{
			p[x][s] = 0;
			for (int l = 1; l < s; l++)
				(p[x][s] += f[y][l] * p[x][s - l]) %= MOD;
		}
	}
	
	for (int i = head[x]; i; i = edge[i].nxt)
	{
		int y = edge[i].to;
		if (y == fa) continue;
		for (int l = 2; l <= sz[x]; l++)
			for (int s = l - 1; s <= sz[x]; s++)
			{
				(f[x][l] += p[x][s] * (l - 1) % MOD * inv(s) % MOD * f[y][l - 1]) %= MOD;
//				printf("  (%d, %d) -> %lld * %d * %lld (/ %d) * %lld -> %lld\n", x, l, p[x][s], l - 1, inv(s), s, f[y][l - 1], f[x][l]);
			}
	}
	
//	if (!is_leaf)
//	{
//		for (int s = 1; s <= n; s++)
//			printf("p[%d][%d] = %lld\n", x, s, p[x][s]);
//		for (int s = 1; s <= n; s++)
//			printf("f[%d][%d] = %lld\n", x, s, f[x][s]);
//		printf("\n");
//	}
	
	if (is_leaf) f[x][1] = 1;
	return;
}

LL ans[MAXN], ult;
void DFS2(int x, int fa)
{
//	printf("ans[%d] = %lld\n", x, ans[x]);
	ult += ans[x];
	for (int i = head[x]; i; i = edge[i].nxt)
	{
		int y = edge[i].to;
		if (y == fa) continue;
		ans[y] = ans[x];
		for (int s = 1; s <= sz[x]; s++)
			for (int l = 1; l <= s; l++)
				(ans[y] += p[x][s] * f[y][l] * (s - l) % MOD * inv(s)) %= MOD;
		DFS2(y, x);
	}
	return;
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	int C, T; cin >> C >> T;
	while (T--)
	{
		cin >> n;
		for (int i = 1; i < n; i++)
		{
			int x, y; cin >> x >> y;
			add(x, y), add(y, x);
		}
		DFS(1, 0);
		DFS2(1, 0);
		(ult += MOD) %= MOD;
		cout << ult << '\n';
		for (int i = 0; i <= n; i++)
			for (int j = 0; j <= n; j++) p[i][j] = f[i][j] = 0;
		fill(sz + 1, sz + n + 1, 0);
		fill(edge + 1, edge + idx + 1, Allan());
		fill(head + 1, head + n + 1, 0); idx = 0;
		fill(ans + 1, ans + n + 1, 0); ult = 0;
	}
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/