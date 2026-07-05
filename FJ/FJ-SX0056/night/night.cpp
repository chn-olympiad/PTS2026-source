#include <bits/stdc++.h>
using namespace std;

const int N = 208;

deque<int> a, b;

void solve()
{
	a.clear(), b.clear();
	int n, m;
	scanf("%d%d", &n, &m);
	a.resize(n);
	b.resize(m);
	for(int i = 0; i < n; i++)
		scanf("%d", &a[i]);
	for(int i = 0; i < m; i++)
		scanf("%d", &b[i]);
	if(a == b)
	{
		puts("Yes\n");
		return;
	}
	for(int s = 0; s < (1 << (n - m)); s++)
	{
		auto c = a;
		for(int i = 0; i < n - m; i++)
			if((s >> i) & 1)
			{
				int x = c.back();
				c.pop_back();
				int y = c.back();
				c.pop_back();
				c.push_front(x ^ y);
			}
			else
			{
				int x = c.front();
				c.pop_front();
				int y = c.front();
				c.pop_front();
				c.push_back(x ^ y);
			}
		if(b == c)
		{
			puts("Yes");
			for(int i = 0; i < n - m; i++)
				printf("%d ", ((s >> i) & 1) + 1);
			puts("");
			return;
		}
	}
	puts("No");
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int cid, T;
	scanf("%d%d", &cid, &T);
	while(T--)
		solve();
	return 0;
}