#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int rt;

int n, m, s, t, ox, oy, r;
vector <int> edge[MAXN];
int vis[MAXN];
int cnt;

void chk (int a, int b)
{
	if (a == rt)
	{
		if (b == rt && r >= 1) cnt ++;
		else if (r >= 2) cnt ++;
	}
	else
	{
		if (a == b && r >= 2) cnt ++;
		else if (b == rt && r >= 1) cnt ++;
		else if (r >= 3) cnt ++;
	}
}

signed main ()
{
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);

	ios :: sync_with_stdio (0);
	cin.tie (0);
	cout.tie (0);

	int c; cin >> c;
	cin >> n;
	for (int i = 1; i <= n - 1; ++ i)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back (v);
		edge[v].push_back (u);
		if (vis[u]) rt = u;
		if (vis[v]) rt = v;
		vis[u] = vis[v] = 1;
	}

	cin >> m;
	while (m --)
	{
		cin >> s >> t >> ox >> oy >> r;
		cnt = 0;
		if (ox == 0)
		{
			if (oy == 0)
			{
				chk (s, t);
			}
			else
			{
				if (s == t) chk (s, t);
				else if (s == rt || t == rt)
				{
					chk (s, t);
					chk (s, s);
				}
				else
				{
					chk (s, t);
					chk (s, rt);
					chk (s, s);
				}
			}
		}
		else
		{
			if (oy == 0)
			{
				if (s == t) chk (s, t);
				else if (s == rt || t == rt)
				{
					chk (s, t);
					chk (t, t);
				}
				else
				{
					chk (s, t);
					chk (rt, t);
					chk (t, t);
				}
			}
			else
			{
				if (s == t) chk (s, t);
				else if (s == rt || t == rt)
				{
					chk (s, t);
					chk (s, s);
					chk (t, s);
					chk (t, t);
				}
				else
				{
					chk (s, t);
					chk (s, rt);
					chk (s, s);
					chk (t, s);
					chk (t, rt);
					chk (t, t);
					chk (rt, s);
					chk (rt, rt);
					chk (rt, t);
				}
			}
		}
		cout << cnt << '\n';
	}

	return 0;
}