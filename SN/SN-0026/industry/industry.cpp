// industry

#include <bits/stdc++.h>

using namespace std;

inline int read()
{
	int val = 0;
	bool si = 0;
	char ch = getchar();
	for (; !isdigit(ch); ch = getchar()) si ^= ch == '-';
	for (;  isdigit(ch); ch = getchar())
		val = (val << 3) + (val << 1) + (ch ^ 48);
	return si == 0 ? val : -val;
}

const int N = 1e5 + 5;

int c, n, m;

vector <int> g[N];

int siz[N];

void dfs(int u, int f)
{
	siz[u] = 1;
	for (int i = 0; i < g[u].size(); i ++)
	{
		int v = g[u][i];
		if (v == f)
			continue;
		dfs(v, u);
		siz[u] = siz[u] + siz[v];
	}
}

int main()
{
	freopen("industry.in" , "r", stdin);
	freopen("industry.out", "w", stdout);
	
	c = read();
	n = read();
	for (int i = 2; i <= n; i ++)
	{
		int u = read();
		int v = read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	m = read();
	for (int i = 1; i <= m; i ++)
	{
		int s = read(), t = read();
		int p = read(), q = read();
		int r = read();
		dfs(s, 0);
		int cnt = 1;
		for (int i = 1; i <= n; i ++)
			if (siz[i] > siz[t])
				cnt ++;
		printf("%d\n", (cnt <= r));
	}
	
	return 0;
}
