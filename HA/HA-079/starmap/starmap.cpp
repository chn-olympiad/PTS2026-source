#include "starmap.h"

void init(int c, int t) {
    return;
}
bool e[505][505];
int ans[505][505], lim, alans, len, b[505];
int change(int cnt,int res)
{
	for (int i=1;i<=cnt;i++)
	{
		for (int j=i+1;j<=cnt;j++)
		{
			e[b[i]][b[j]] ^= 1;
			if (e[b[i]][b[j]]) res++;
			else res--;
		}
	}
	return res;
}
void dfs(int n,int t,int l,int res)
{
	if (t == lim) return;
	len = std::max(len,t);
	alans = std::max(alans,res);
	for (int i=0;i<(1<<n);i++)
	{
		int cnt = 0;
		for (int j=0;j<n;j++)
		{
			if (i & (1<<j)) 
			{
				b[++cnt] = j+1;
			}
		}
		if (cnt != l) continue;
		int res2 = change(cnt,res);
		if (res2 > res)
		{
			for (int j=1;j<=cnt;j++) ans[t][j] = b[j];
			dfs(n,t+1,l,res2);
		}
		change(cnt,res);
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    for (int i=1;i<=n;i++)
    {
    	for (int j=1;j<=n;j++)
    	{
    		e[i][j] = 0;
		}
	}
	alans = m;
    for (int i=0;i<m;i++)
    {
    	if (u[i] > v[i]) std::swap(u[i],v[i]);
    	e[u[i]][v[i]] = 1;
	}
	lim = p;
	dfs(n,1,k,m);
	report(alans);
	for (int t=1;t<=len;t++)
	{
		std::vector<int> s;
		for (int i=1;i<=k;i++)
		{
			s.push_back(i);
		}
		invert(s);
		t++;
	}
}
