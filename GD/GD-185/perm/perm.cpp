#include "perm.h"
#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
const int N = 3e4 + 5;

void init(int c, int t){return;}

int f[N];
int find(int x){return f[x] = (x ^ f[x]) ? f[x] = find(f[x]) : x;}

int pos[N];
std::vector <int> perm(int n)
{
	int pos0 = n;
	vector <int> ans;ans.resize(n);
	for(int i = 0;i < n;i++)pos[i] = n, f[i] = i;f[n] = n, f[n - 1] = n;

	pos[ans[0] = query(1, n - 1)] = 0, f[0] = 1, pos[ans[n - 1] = query(0, n - 2)] = n - 1;
	if(!ans[0])pos0 = 0;
	if(!ans[n - 1])pos0 = n - 1;
	if(pos0 != n - 1)
		for(int i = n - 3, lst = ans[n - 1];i >= 0;i--)
		{
			int now = query(0, i);
			if(now != lst)pos[ans[i + 1] = now] = i + 1, f[i + 1] = find(i + 2);
			if(!now){pos0 = i + 1;break;}
			lst = now;
		}
	if(pos0 != 0)
		for(int i = 2, lst = ans[0];i <= pos0;i++)
		{
			int now = query(i, n - 1);
			if(now != lst)pos[ans[i - 1] = now] = i - 1, f[i - 1] = find(i);
			lst = now;
		}

	for(int i = 0, l = n - 1, r = 0;i < n;i++)
	{
		if(pos[i] == n)
		{
			int x = find(l + 1);
			ans[x] = i, pos[i] = x;
			f[x] = find(x + 1);
		}
		else l = min(l, pos[i]), r = max(r, pos[i]);
	}
	return ans;
}
