#include<bits/stdc++.h>
using namespace std;
const int N = 2010;
int c;
int n, q;
vector<int> g[N], rts[N];
int s, t, ox, oy, r;
int dis[N];
int dfs(int u, int fa)
{
    if(g[u].size() <= 1 && fa != 0)
    {
        dis[u] = 1;
        return 1;
    }
	dis[u] = 0;
	for(int i = 0;i < g[u].size();i ++)
	{
	    int v = g[u][i];
	    if(v == fa) continue;
		dis[u] = max(dis[u], dfs(v, u));
	}
	dis[u] ++;
	return dis[u];
}
void get_dfs(int u, int fa)
{
    if(g[u].size() <= 1 && fa != 0) return ;
	for(int i = 0;i < g[u].size();i ++)
	{
	    int v = g[u][i];
	    if(v == fa) continue;
		rts[u].push_back(dis[v]);
		get_dfs(v, u);
		for(auto rt : rts[v])
			rts[u].push_back(rt);
	}
	return ;
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c;
	cin >> n;
	for(int i = 1;i < n;i ++)
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> q;
	if(c <= 8)
	{
		while(q --)
		{
			cin >> s >> t >> ox >> oy >> r;
			memset(dis, 0, sizeof dis);
			for(int i = 1;i <= n;i ++) rts[i].clear();
			dfs(s, 0);
			int ranks = 1;
			get_dfs(s, 0);
			//for(int i = 1;i <= n;i ++) cout << dis[i] << " ";
			//cout << endl;
			for(int i = 1;i <= n;i ++)
				if(rts[i].empty()) continue;
				else
                {
                    sort(rts[i].begin(), rts[i].end());
                    for(int j = 0;j < rts[i].size() / 2;j ++)
                        swap(rts[i][j], rts[i][rts[i].size() - j - 1]);
                    //for(int j = 0;j < rts[i].size();j ++)
                     //   cout << rts[i][j] << " ";
                    //cout <<endl;
                }
			for(int i = 1;i <= n;i ++)
			{
				int flag = 0;
				if(rts[i].empty()) continue;
                if(rts[t].empty())
                {
                    ranks ++;
                    continue;
                }
				for(int j = 0;j < min(rts[t].size(), rts[i].size());j ++)
				{
					if(rts[i][j] > rts[t][j])
					{
						flag = 1;
						break;
					}
					if(rts[i][j] < rts[t][j])
					{
						flag = 2;
						break;
					}
				}
				if(!flag && rts[i].size() > rts[t].size()) flag = 1;
				if(flag == 1) ranks ++;
			}
			//cout << ranks << endl;
			if(ranks <= r) puts("1");
			else puts("0");
		}
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
*/
