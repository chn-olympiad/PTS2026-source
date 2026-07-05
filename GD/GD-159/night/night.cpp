#include<bits/stdc++.h>
using namespace std;
const int N = 260;
int n, m;
int a[N], b[N], s[N];
int f[N][N][2], g[N][N][N];
bool h[N][N][N];
void wk(int x, int y, int z, int v)
{
	printf("Yes\n");
	for(int i = 1; i <= n - m; i++)printf("1 ");
	printf("\n");
}
bool check(int v)
{
	for(int i = 1; i <= n; i++)s[i] = s[i - 1] ^ a[i];
	for(int i = 1; i <= n + 1; i++)
	{
		memset(f[i], 0x3f, sizeof f[i]);
		memset(h[i], 0, sizeof h[i]);
		f[i][0][0] = f[i][0][1] = i - 1;
		h[i][0][i - 1] = 1;
		for(int j = 1; j <= m && j <= n - i + 1; j++)
		{
			for(int k = f[i][j - 1][0] + 4; k <= n; k += 3)
				if((s[k]^s[f[i][j - 1][0]]) == b[j])
				{
					f[i][j][0] = k;
					break;
				}
			for(int k = f[i][j][0]; k <= n; k += 3)
				if(s[k] == s[f[i][j][0]])
					h[i][j][k] = 1;
			f[i][j][1] = min(f[i][j][1], f[i][j][0]);
			for(int k = i + j - 1; k <= n; k++)
			{
				if(a[k] == b[j])
				h[i][j][k] |= h[i][j - 1][k - 1];
				if(h[i][j][k])f[i][j][1] = min(f[i][j][1], k);
			}
			for(int k = f[i][j - 1][1] + 4; k <= n; k += 3)
				if((s[k]^s[f[i][j - 1][1]]) == b[j])
				{
					f[i][j][1] = k;
					break;
				}
		}
	}
	if(f[1][m][1] <= n && n % 3 == f[1][m][1] % 3)
	{
		wk(0, 0, 0, v);
		return 1;
	}
	for(int i = n + 1; i; i--)
	{
		for(int j = m + 1; j; j--)
		{
			memset(g[i][j], 0x3f, sizeof g[i][j]);
			g[i][j][0] = i - 1;
			for(int k = 1; k <= min(n - i + 1, m - j + 1); k++)
			{
				int now = g[i][j][k - 1] + 2;
				while(now <= n)
				{
					if((s[now] ^ s[g[i][j][k - 1]]) == b[j + k - 1])
					{
						g[i][j][k] = now;
						break;
					}
					now += 3;
				}
			}
		}
	}
	for(int x = 1; x <= n; x++)
	for(int y = 0; x + y <= n; y++)
	if(((y - x) % 3 + 3) % 3 == 1)
	{
		for(int z = 1; z <= m; z++)
		if((s[n] ^ s[n - y] ^ s[x]) == b[z])
		{
			int l = g[x + 1][z + 1][m - z];
			if(l <= n && f[l + 1][z - 1][1] <= n - y && s[f[l + 1][z - 1][1]] == s[n - y] && (n - y) % 3 == f[l + 1][z - 1][1] % 3)
			{
				wk(x, y, z, v);
				return 1;
			}
		}
	}
	return 0;
}
void slove()
{
	scanf("%d%d", &n, &m);
	int w = 0;
	for(int i = 1; i <= n; i++)scanf("%d", a + i), w ^= a[i];
	for(int i = 1; i <= m; i++)scanf("%d", b + i), w ^= b[i];
	if(w)
	{
		printf("No\n");
		return;
	}
	if(!check(0))
	{
		for(int i = 1; i < n - i + 1; i++)swap(a[i], a[n - i + 1]);
		for(int i = 1; i < m - i + 1; i++)swap(b[i], b[m - i + 1]);
		if(!check(1))
			printf("No\n");
	}
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	scanf("%d%d", &c, &t);
	while(t--)slove();
	return 0;
}
