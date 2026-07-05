#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 30010;
int ans[N], ch[N];
vector<int>e[N];
vector<int> perm(int n)
{
	memset(ch, 0, sizeof ch);
	int x = n - 1, las = n;
	for(int i = 0; i <= n; i++)e[i].clear();
	while(true)
	{
		int v;
		if(x)v = query(0, x - 1);
		else v = 0;
		if(v == las)e[las].push_back(x);
		else
		{
			ans[x] = v;
			ch[v] = 1;
			las = v;
		}
		if(!v)break;
		x--;
	}
	ans[x] = 0;
	las = n;
	for(int i = 0; i < x; i++)
	{
		int v = query(i + 1, n - 1);
		if(v == las)e[las].push_back(i);
		else
		{
			ans[i] = v;
			ch[v] = 1;
			las = v;
		}
	}
	vector<int>d;
	for(int i = n - 1; i; i--)
	{
		if(!ch[i])d.push_back(i);
		for(int to : e[i])
		{
			ans[to] = d.back();
			d.pop_back();
		}
	}
	vector<int>res;
	for(int i = 0; i < n; i++)res.push_back(ans[i]);
	return res;
}
void init(int c, int t)
{
}
