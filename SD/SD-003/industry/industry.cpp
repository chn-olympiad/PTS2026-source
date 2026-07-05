#include <bits/stdc++.h>
using namespace std;
const int N = 5000;
int c, n, m, s, t;
vector<int> g[N], x[N];
int grt[N][N];
bool vis[N];
int rd()
{
	int x=0, f=1; char c=getchar();
	while(c<'0'||c>'9') f-=2*(c=='-'),c=getchar();
	while(c>='0'&&c<='9') x=x*10+c-'0', c=getchar();
	return x*f;
}
int gt(int a, int b)
{
	if(!a) return 1;
	if(!b) return -1;
	for(int i = 0; i < min(x[a].size(), x[b].size()); i++)
	{
		if(x[a][i] == x[b][i]) continue;
		if(x[a][i]==0) return 1;
		if(x[b][i]==0) return -1;
		int f = grt[x[a][i]][x[b][i]];
		if(f) return f;
	}
	if(x[a].size()!=x[b].size()) return x[a].size()>x[b].size();
	return 0;
}
bool cmp(int a, int b)
{
	return grt[a][b] <= 0;
}
void dfs(int u, int fa)
{
	vis[u] = 1;
	for(int v : g[u])
	{
		if(v == fa) continue;
		dfs(v, u);
		x[u].push_back(v);
	}
	if(x[u].size()==0) x[u].push_back(0);
	else sort(x[u].begin(), x[u].end(), cmp);
	for(int i = 1; i <= n; i++) if(vis[i]) grt[u][i] = gt(u, i), grt[i][u] = -grt[u][i];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c >> n;
	for(int i = 1; i < n; i++)
	{
		int u=rd(), v=rd();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	while(m--)
	{
		memset(vis, 0, sizeof(vis));
		for(int i = 1; i <= n; i++) x[i].clear();
		int ox, oy, r;
		s=rd(), t=rd(), ox=rd(), oy=rd(), r=rd();
		dfs(s, 0);
		vector<int> v2;
		for(int i = 1; i <= n; i++) v2.push_back(i);
		sort(v2.begin(), v2.end(), cmp);
		int cnt = 0, cnt2 = 0;
		for(int i = 0; i < n; i++)
		{
			if(!i||grt[v2[i-1]][v2[i]]) cnt2++;
			if(v2[i]==t) cnt = cnt2;
		}
		if(cnt <= r) printf("1\n");
		else printf("0\n");
	}
	return 0;
}

