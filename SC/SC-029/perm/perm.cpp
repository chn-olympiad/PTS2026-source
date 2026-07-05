#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4,inf = 1e9;
int m;
int l[N + 5],r[N + 5];
int p[N + 5],L[N + 5],R[N + 5],vis[N + 5];
vector <int> ans;
pair <int,int> pos[N + 5];
void init(int c, int t)
{
	
}
vector<int> perm(int n) 
{
	for(int i = 0;i < n;i++)vis[i] = 0,p[i] = inf;
	for(int i = 0;i < n - 1;i++)
		l[i] = query(0,i);
	for(int i = 1;i < n;i++)
		r[i] = query(i,n - 1);
	for(int i = 0;i < n - 1;i++)
	{
		if(i == n - 2||l[i] != l[i + 1])
			p[i + 1] = l[i];
	}
	for(int i = 1;i < n;i++)
	{
		if(i == 1||r[i] != r[i - 1])
			p[i - 1] = r[i];
	}
	L[0] = inf;
	for(int i = 1;i < n;i++)
		L[i] = min(L[i - 1],p[i - 1]);
	R[n - 1] = inf;
	for(int i = n - 2;~i;i--)
		R[i] = min(R[i + 1],p[i + 1]);
	m = 0;
	for(int i = 0;i < n;i++)
		if(p[i] == inf)pos[++m] = {max(L[i],R[i]),i};
		else vis[p[i]] = 1;
	sort(pos + 1,pos + m + 1);
	for(int i = 0,j = 1;i < n;i++)
		if(!vis[i])
		{
			p[pos[j].second] = i;
			j++;
		}
	ans.clear();
	for(int i = 0;i < n;i++)
		ans.push_back(p[i]);
	return ans;
}