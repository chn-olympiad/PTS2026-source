#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
int op;
bool b[30002], c[30002];
int v[30002], V[30002];
inline vector<int> perm(int n)
{
	vector<int> ans(n);
	if(op == 11 || op == 12)
	{
		int x, p = -1;
		for(int i = n - 2;i >= 0;-- i)
		{
			x = query(0, i);
			if(x > 0) ans[i + 1] = x;
			if(x == 0)
			{
				ans[i + 1] = 0, p = i;
				break;
			}
		}
		if(p == -1) ans[0] = 0;
		else for(int i = p;i >= 0;-- i) ans[i] = query(i + 1, n - 1);
		return ans;
	}
	ans[0] = query(1, n - 1), ans[n - 1] = query(0, n - 2);
	int lst = ans[0], x = -1;
	for(int i = 0;i < n;++ i) b[i] = c[i] = v[i] = V[i] = 0;
	for(int i = 0;i < n - 2;++ i)
	{
		x = query(0, i);
		if(x != lst) ans[i] = lst, b[lst] = 1, lst = x, c[i] = 1, v[i] = lst;
		else continue;
	}
	if(x != ans[n - 1] && n > 2) ans[n - 2] = x, b[x] = c[n - 2] = 1;
	lst = ans[n - 1], x = -1;
	for(int i = n - 1;i > 1;-- i)
	{
		x = query(i, n - 1);
		if(x != lst) ans[i] = lst, b[lst] = 1, lst = x, c[i] = 1, V[i] = lst;
		else continue;
	}
	if(x != ans[0] && n > 2) ans[1] = x, b[x] = c[1] = 1;
	lst = 1;
	for(int i = 0;i < n;++ i)
	{
		if(v[i] > 0)
		{
			int j, k;
			for(j = i - 1, k = lst;j > 0, k < v[i];-- j, ++ k)
			{
				while(b[k] && k < v[i]) ++ k;
				if(k == v[i]) break;
				while(c[j] && j > 0) -- j;
				if(j == 0) break;
				ans[j] = k;
				b[k] = c[j] = 1;
			}
			lst = v[i] + 1;
		}
	}
	lst = 1;
	for(int i = n - 1;i >= 0;-- i)
	{
		if(V[i] > 0)
		{
			int j, k;
			for(j = i + 1, k = lst;j < n - 1, k < V[i];++ j, ++ k)
			{
				while(b[k] && k < V[i]) ++ k;
				if(k == V[i]) break;
				while(c[j] && j < n - 1) ++ j;
				if(j == n - 1) break;
				ans[j] = k;
				b[k] = c[j] = 1;
			}
			lst = V[i] + 1;
		}
	}
	lst = 0;
	for(int i = 0;i < n;++ i)
	{
		if(!c[i])
		{
			for(int j = lst;j < n;++ j)
			{
				if(!b[j])
				{
					b[j] = 1;
					lst = j + 1;
					ans[i] = j;
					break;
				}
			}
		}
	}
	return ans;
}
inline void init(int c, int t)
{
	op = c;
	return;
}
