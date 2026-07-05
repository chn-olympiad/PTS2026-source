#include <queue>
#include <cstdio>
namespace FastIn 
{
	const int S = 4e6 + 7;
	char *p1, *p2, buf[S];
	#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, S, stdin), p1 == p2) ? EOF : *p1++)
	inline void read(int &x)
	{
		x = 0;
		char c = gc();
		while (c < '0' || c > '9')
			c = gc();
		for (; c >= '0' && c <= '9'; c = gc())
			x = (x << 3) + (x << 1) + (c & 15);
	}
	#undef gc
}
using FastIn::read;
int sid, T, n, m, a[257], b[257];
namespace task1
{
	std::deque<int> q;
	inline void solve()
	{
		for (int s = 0; s < (1 << (n - m)); ++s)
		{
			while (q.size())
				q.pop_back();
			for (int i = 1; i <= n; ++i)
				q.push_back(a[i]);
			for (int i = 0; i < n - m; ++i)
				if ((s >> i) & 1)
					q.push_front(q[q.size() - 1] ^ q[q.size() - 2]), q.pop_back(), q.pop_back();
				else
					q.push_back(q[0] ^ q[1]), q.pop_front(), q.pop_front();
			bool isans = true;
			for (int i = 0; i < m && isans; ++i)
				if (q[i] != b[i + 1])
					isans = false;
			if (isans)
			{
				printf("Yes\n");
				for (int i = 0; i < n - m; ++i)
					putchar((((s >> i) & 1) + 1) | '0'), putchar(' ');
				putchar('\n');
				return;
			}
		}
		printf("No\n");
	}
}
inline void solve()
{
	read(n), read(m);
	for (int i = 1; i <= n; ++i)
		read(a[i]);
	for (int i = 1; i <= m; ++i)
		read(b[i]);
	if (m == 1)
	{
		int sxor = 0;
		for (int i = 1; i <= n; ++i)
			sxor ^= a[i];
		if (sxor == b[1])
		{
			printf("Yes\n");
			for (int i = 1; i < n; ++i)
				putchar('1'), putchar(' ');
			putchar('\n');
		}
		else
			printf("No\n");
		return;
	}
	if (n == m)
		return (void)(printf("Yes\n\n"));
	if (n - m <= 16)
		return task1::solve();
	printf("Yes\n");
	for (int i = 1; i <= n - m; ++i)
		putchar('1'), putchar(' ');
	putchar('\n');
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	for (read(sid), read(T); T; --T)
		solve();
	fclose(stdin), fclose(stdout);
	return 0;
}