#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 3e4 + 7;

void init(int c, int t)
{
	return;
}

int pos[N];

bool vis[N];

void find(int st, int l, int r, int x)
{
	int mid = 0;

	while(l <= r)
	{
		mid = (l + r) / 2;
		
		if(mid >= st)
		{
			if(query(st, mid) == x)l = mid + 1;
			else r = mid - 1; 
		}
		else
		{
			if(query(mid, st) == x)r = mid - 1;
			else l = mid + 1;
		}
	}
	
	if(st <= l)pos[x] = l;
	else pos[x] = r; 
}

vector<int> perm(int n)
{	
	memset(pos, -1, sizeof pos);
	memset(vis, 0, sizeof vis);
	vector<int> ans(n, -1);
	 
	if(n == 2)
	{
		ans[1] = query(0, 0);
		ans[0] = (ans[1] ^ 1);
		
		return ans;
	}
	
	find(0, 0, n - 1, 0);
	if(query(0, pos[0]) == 1)find(pos[0], pos[0], n - 1, 1);
	else find(pos[0], 0, pos[0], 1);
	
	ans[pos[0]] = 0;
	ans[pos[1]] = 1;
	
	int L = min(pos[1], pos[0]);
	int R = max(pos[1], pos[0]);
	
	vis[0] = vis[1] = 1;
	
	int now = query(L, R);
	
	int p = 0;
	
	for(int i(L + 1); i <= R - 1; ++i)
	{
		if(ans[i] == -1)
		{
			while(vis[p] && p + 1 < now)p++;
			if(!vis[p] && p < now)ans[i] = p, vis[p] = 1, p++; 
		}
	}
	
	while(now <= n - 1)
	{	
		if(query(0, R) == now)find(L, R, n - 1, now);
		else find(R, 0, L, now);
		
		L = min(pos[now], L);
		R = max(pos[now], R);
		
		ans[pos[now]] = now;
		vis[now] = 1;
		
		now = query(L, R);
		
		for(int i(L + 1); i <= R - 1; ++i)
		{
			if(ans[i] == -1)
			{
				while(vis[p] && p + 1 < now)p++;
				if(!vis[p] && p < now)ans[i] = p, vis[p] = 1, p++; 
			}
		}
	}
	
	p = 0;
	
	for(int i(0); i <= n - 1; ++i)
	{
		if(ans[i] == -1)
		{
			while(vis[p])p++;
			if(!vis[p])ans[i] = p, vis[p] = 1, p++;
		}
	}
	
	return ans;
}
