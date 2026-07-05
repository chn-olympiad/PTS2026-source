#include <cstdio>
#include <cstring>

const int MX = 260;

int a[MX], b[MX];

namespace solve
{
int ans[MX];

bool solve(int n, int m)
{
	for (int s = 0; s < 1 << n - m; s++)
	{
		static int ta[MX << 1];

		memcpy(ta + MX, a + 1, sizeof(int) * n);
		int l = 0, r = n - 1;
		for (int i = 0; i < n - m; i++)
		{
			if (s & 1 << i)
			{
				ta[MX + --l] = ta[MX + r] ^ ta[MX + r - 1];
				r -= 2;
			}
			else
			{
				ta[MX + ++r] = ta[MX + l] ^ ta[MX + l + 1];
				l += 2;
			}
		}
		for (int i = 1; i <= m; i++)
			if (ta[MX + l + i - 1] != b[i])
				goto fail;
		for (int i = 1; i <= n - m; i++)
			ans[i] = 1 + (s >> i - 1 & 1);
		return true;
fail:;
	}
	return false;
}
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t, n, m;
	scanf("%d%d", &c, &t);
	while (t--)
	{
		scanf("%d%d", &n, &m);
		for (int i = 1; i <= n; scanf("%d", a + i++));
		for (int i = 1; i <= m; scanf("%d", b + i++));
		if (solve::solve(n, m))
		{
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++)
				printf("%d ", solve::ans[i]);
			putchar('\n');
		}
		else
			printf("No\n");
	}
}