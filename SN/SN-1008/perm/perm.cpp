//SN-1008 李中易 西安辅轮中学
#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;

void init (int c, int t) { return; }

int lef[30010], rig[30010];

int findl(int now)
{
	if (lef[now] == now)  return now;
	return lef[now] = findl(lef[now]);
}
int findr(int now)
{
	if (rig[now] == now)  return now;
	return rig[now] = findr(rig[now]);
}

std::vector<int> perm(int n)
{
	for (int i = 0; i < n; i++)  lef[i] = rig[i] = i;
	vector<int>ans;
	int l, r;
	l = r = 0;
	for (int i = 0; i < n; i++)  ans.push_back(-1);
	for (int i = 1 << 14; i > 0; i >>= 1)  if (r + i < n)  if (query(l, r + i) == 0)  r += i;
	r++; l = r;
	if(query(0, 0) == 1)  l = r = 0;
	ans[l] = 0;
	for (int i = 1; i < n; )
	{
		if (query(l, n - 1) != i)
		{
			for (int j = 1 << 14; j > 0; j >>= 1)  if (r + j < n)  if (query(l, r + j) == i)  r += j;
			r++;
			int now = i, nxt = query(l, r) - 1;
			i = nxt + 1;
			int j = r;
			for(int k = now; k <= nxt; k++)
			{
				while(ans[j] != -1)  lef[j] = j - 1, j=findl(j);
				ans[j] = k;
			}
			continue;
		}
		for (int j = 1 << 14; j > 0; j >>= 1)  if (l - j >= 0)  if (query(l - j, r) == i)  l -= j;
		if (l > 0)
		{
			l--;
			int now = i, nxt = query(l, r) - 1;
			i = nxt + 1;
			int j = l;
			for(int k = now; k <= nxt; k++)
			{
				while(ans[j] != -1)  rig[j] = j + 1, j=findr(j);
				ans[j] = k;
			}
		}
	}
	return ans;
}

//丸辣 , 是交互题 , 我没救了 QWQ 
