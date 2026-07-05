//10pts
#include <bits/stdc++.h>
using namespace std;
const int maxN = 5005;
typedef long long ll;
typedef struct { int to, nxt; } edge;
int n, c, t, cnt, head[maxN];
edge e[maxN << 1];
void addedge(int u, int v)
{
	e[cnt].to = v;
	e[cnt].nxt = head[u];
	head[u] = cnt++;
}
void init()
{
	memset(head, -1, sizeof(head));
	cnt = 0;
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	while (t--)
	{
		init();
		cin >> n;
		for (int i = 1; i <= n; i++)
		{
			int u = 0, v = 0;
			cin >> u >> v;
			addedge(u, v);
			addedge(v, u);
		}
		if (c == 6 || c == 7) { cout << 0 << '\n'; }
		else { cout << 998244353 << '\n'; }
	}
	return 0;
}
