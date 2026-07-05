#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;

void init(int c, int T) {}

vector <int> perm(int n)
{
	int i, flag[N], val[N];
	vector <int> ans;
	
	for(i = 0; i < n; i++)
		ans.push_back(-1), val[i] = flag[i] = 0;
	
	int mex = n;
	for(i = 1; i < n; i++)
	{
		int t = query(i, n - 1);
		if(t != mex) mex = ans[i - 1] = t;
		if(mex == 0) break;
	}
	
	mex = n;
	for(i = n - 2; i >= 0; i--)
	{
		if(ans[i + 1] == 0) break;
		int t = query(0, i);
		if(t != mex) mex = ans[i + 1] = t;
		if(mex == 0) break;
	}
	
	int p, tmp;

	for(i = 0; i < n; i++)
	{
		if(ans[i] >= 0)
			flag[ans[i]] = 1;
		if(ans[i] == 0)
			p = i;
	}
	
	for(i = n - 1; i > p; i--)
	{
		if(ans[i] >= 0) tmp = ans[i];
		else val[i] = tmp;
	}
	for(i = 0; i < p; i++)
	{
		if(ans[i] >= 0) tmp = ans[i];
		else val[i] = tmp;
	}
	
	int x = 0;
	for(i = p - 1; i >= 0; i--)
	{
		if(ans[i] >= 0) continue;
		while(flag[x] || x < val[i]) x++;
		flag[x] = 1, ans[i] = x; 
	}
	x = 0;
	for(i = p + 1; i < n; i++)
	{
		if(ans[i] >= 0) continue;
		while(flag[x] || x < val[i]) x++;
		flag[x] = 1, ans[i] = x; 
	}
	
	return ans;
}