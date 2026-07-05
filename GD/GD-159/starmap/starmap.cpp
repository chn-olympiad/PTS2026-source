#include<bits/stdc++.h>
#include "starmap.h"
#define g(a, b) ma[min(a, b)][max(a,b)]
using namespace std;
const int N = 510;
void init(int c, int t)
{
}
int ma[N][N], d[N], vis[N];
mt19937 rnd(time(0));
void get(int n, int k, vector<int>&s)
{
	for(int i = 1; i <= k; i++)d[i] = 1;
	for(int i = 1; i <= n - k; i++)
		d[rnd() % (k + 1) + 1]++;
	int now = 0;
	for(int i = 1; i <= k; i++)
		now += d[i], s.push_back(now);
}
vector<vector<int>>bac;
int sn;
void work(int a, int b, int c)
{
	vector<int>s = {a, b, c};
	bac.push_back(s);
	g(a, b) ^= 1;
	g(b, c) ^= 1;
	g(a, c) ^= 1;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	sn = n;
	if(k == 3)
	{
		memset(ma, 0, sizeof ma);
		bac.clear();
		memset(vis, 0, sizeof vis);
		memset(d, 0, sizeof d);
		for(int i = 0; i < m; i++)
			g(u[i], v[i]) = 1, d[u[i]] ^= 1, d[v[i]] ^= 1;
		vector<int>s1, s2;
		for(int i = 1; i <= n; i++)
		{
			if(d[i]^((n - 1)&1)) s1.push_back(i);
			else s2.push_back(i);
		}
		for(int i = 0; i < s1.size(); i += 2)
		{
			int a = s1[i], b = s1[i + 1];
			vis[a] = vis[b] = 1;
			if(i + 2 == s1.size() && s2.size() == 0)break;
			int bg = 0;
			for(int j = 1; j <= n; j++)
				if(!vis[j])
				{
					if(!bg)bg = j;
					else
					{
						if(!g(a, j)) work(a, bg, j);
						if(!g(b, j)) work(b, bg, j);
					}
				}
			if(g(a, b))work(a, b, bg);
		}
		for(int to : s2)
		{
			vis[to] = 1;
			int bg = 0;
			for(int j = 1; j <= n; j++)
				if(!vis[j])
				{
					if(!bg)bg = j;
					else if(!g(to, j)) work(to, j, bg);
				}
		}
		int sum = 0;
		for(int i = 1; i <= n; i++)
			for(int j = i + 1; j <= n; j++)
			{
				sum += ma[i][j];
			}
		report(sum);
		for(auto to : bac)invert(to);
		return;
	}
	int ans = m;
	vector<vector<int>>res, now;
	int sg = 0;
	while(sg <= 500000)
	{
		int ma[n + 5][n + 5];
		memset(ma, 0, sizeof ma);
		now.clear();
		for(int j = 0; j < m; j++)
			ma[u[j]][v[j]] = 1;
		int sum = m;
		int las = sg;
		for(int j = 1; j <= p && sg <= 500000 && sg - las <= 10000; j++)
		{
			sg++;
			vector<int>s;
			get(n, k, s);
			int ls = sum;
			for(int a = 0; a < s.size(); a++)
				for(int b = a + 1; b < s.size(); b++)
				{
					if(ma[s[a]][s[b]])
					{
						ma[s[a]][s[b]] = 0;
						sum--;
					}
					else
					{
						ma[s[a]][s[b]] = 1;
						sum++;
					}
				}
			if(sum < ls)
			{
				for(int a = 0; a < s.size(); a++)
					for(int b = a + 1; b < s.size(); b++)
					{
						if(ma[s[a]][s[b]])
						{
							ma[s[a]][s[b]] = 0;
							sum--;
						}
						else
						{
							ma[s[a]][s[b]] = 1;
							sum++;
						}
					}
				j--;
				continue;
			}
			now.push_back(s);
			if(sum > ans)
			{
				ans = sum;
				res = now;
			}
		}
	}
	report(ans);
	for(auto to : res)
		invert(to);
}
