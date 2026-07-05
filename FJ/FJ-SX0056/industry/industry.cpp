#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 8;

int cid;
int n, q;
int head[N], nxt[N * 2], ver[N * 2], tot = 1;
int fat[N], dep[N];

void add(int u, int v)
{ nxt[++tot] = head[u], ver[tot] = v, head[u] = tot; }

void dfs(int u, int fa)
{
	fat[u] = fa;
	dep[u] = dep[fa] + 1;
	for(int i = head[u]; i; i = nxt[i])
	{
		const int v = ver[i];
		if(v == fa)
			continue;
		dfs(v, u);
	}
}

vector<int> get_chain(int u, int v)
{
	vector<int> c;
	while(u != v)
	{
		if(dep[u] > dep[v])
		{
			c.push_back(u);
			u = fat[u];
		}
		else
		{
			c.push_back(v);
			v = fat[v];
		}
	}
	c.push_back(u);
	return c;
}

int count_union(int s, int t, int ox, int oy)
{
	if(ox == 0 && oy == 0)
		return s == t;
	if(ox == 1 && oy == 1)
		return (int)get_chain(s, t).size();
	auto c = get_chain(s, t);
	if(ox == 0)
	{
		for(int x : c)
			if(x == s)
				return 1;
		return 0;
	}
	else
	{
		for(int x : c)
			if(x == t)
				return 1;
		return 0;
	}
}

namespace sqA
{

int rt;
int d[N];

vector<int> get_chain(int u, int v)
{
	if(u == v)
		return {u};
	else if(u == rt || v == rt)
		return {u, v};
	else
		return {u, rt, v};
}

int f(int u, int v)
{
	if(u == v)
		return 1;
	if(u == rt || v == rt)
		return 2;
	return 3;
}

void solve()
{
	scanf("%d", &n);
	for(int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v), d[u]++, d[v]++;
	for(int i = 1; i <= n; i++)
		if(d[i] == n - 1)
		{
			rt = i;
			break;
		}
	int q;
	scanf("%d", &q);
	for(int tt = 1; tt <= q; tt++)
	{
		if(tt == 265)
			fputs("", stdout);
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		vector<int> x, y;
		if(ox == 0)
			x = {s};
		else
			x = get_chain(s, t);
		if(oy == 0)
			y = {t};
		else
			y = get_chain(s, t);
		int ans = 0;
		for(int u : x)
			for(int v : y)
				ans += (f(u, v) <= r);
		printf("%d\n", ans);
	}
}

}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d", &cid);
	if(cid == 1)
		sqA::solve(), exit(0);
	scanf("%d", &n);
	for(int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v), add(u, v), add(v, u);
	dfs(1, 0);
	scanf("%d", &q);
	while(q--)
	{
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if(r == 1)
			printf("%d\n", count_union(s, t, ox, oy));
	}
	return 0;
}