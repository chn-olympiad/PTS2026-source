#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
using ll = long long;
void init(int c, int t)
{
	return ;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	priority_queue<pair<int, int> > q;
	constexpr int N = 600;
	bool b[N][N];int sz[N], ans, kn;
	for(int i = 1;i <= n;i ++) sz[i] = 1;
	for(int i = 0;i < m;i ++) b[u[i]][v[i]] = b[v[i]][u[i]] = 1, sz[u[i]] ++, sz[v[i]] ++;
	for(int i = 1;i <= n;i ++) q.push({sz[i] - n, i});
	while(!q.empty())
	{
		int i = q.top().second;q.pop();
		if(n - sz[i] >= (k + 1) / 2)
		{
			vector<int> s;int cnt = 1;s.push_back(i);
			for(int j = 1;j <= n;j ++) 
			{
				if(!b[i][j] && j != i) s.push_back(j), cnt ++;
				if(cnt == k) break;
			}
			if(cnt < k) 
				for(int j = 1;j <= n;j ++) 
				{
					if(b[i][j]) s.push_back(j), cnt ++;
					if(cnt == k) break;
				}
			for(auto x : s)
				for(auto y : s)
					if(x != y && x < y)
						b[x][y] = b[y][x] = b[x][y] ^ 1, sz[x] += (b[x][y] ? 1 : -1), sz[y] += (b[x][y] ? 1 : -1);
			if(cnt == k && kn < p) invert(s), kn ++;
			q.push({sz[i] - n, i});
		}
 		int su = 0;
  		for(int x = 1;x <= n;x ++)
           	for(int y = 1;y <= n;y ++)
          		su += b[x][y];
		ans = max(ans, su / 2); 
	}
	report(ans);
}

