#include <bits/stdc++.h>
using namespace std;

int ccc, n, k, m, h[100005], s, t, ox, oy, r;

struct node
{
	int u, v, n;
} d[100005];

void cun(int u, int v)
{
	d[++k].u = u, d[k].v = v;
	d[k].n = h[u], h[u] = k;
}

void solve();

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &ccc, &n);
	for (int i = 1, u, v; i < n; i++)
	{
		scanf("%d%d", &u, &v);
		cun(u, v);
		cun(v, u);
	}
	scanf("%d", &m);
	while (m--)
	{
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		solve();
		printf("%d\n", 0);
	}
	return 0;
}
