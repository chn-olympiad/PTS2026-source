#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
bool A,B,C;
stack<int> s;
void init(int c, int t)
{
	A = (c == 9 || c == 10);
	B = (c == 11 || c == 12);
}
vector<int> solveA(int n)
{
	vector<int> ans(n);
	ans[0] = 0;
	int x = 1;
	for (int i = 1; i < n; ++i)
	{
		int y = query(0, i);
		if (x == y)
		{
			s.push(i);
			continue;
		}
		ans[i] = x;
		for (int j = x + 1; j < y; ++j) ans[s.top()] = j,s.pop();
		x = y;
	}
	return ans;
}
vector<int> solveB(int n)
{
	vector<int> ans(n);
	int l = 0,r = n - 1,res = n - 1;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (!query(0, mid)) l = mid + 1;
		else r = mid - 1,res = mid;
	}
	l = r = res;
	ans[res] = 0;
	for (int i = 1; i < n; ++i)
	{
		if (l >= 2 && query(l - 2, r) == i + 2)
		{
			ans[--l] = i;
			ans[--l] = ++i;
			continue;
		}
		if (r <= n - 3 && query(l, r + 2) == i + 2)
		{
			ans[++r] = i;
			ans[++r] = ++i;
			continue;
		}
		if (l && query(l - 1, r) == i + 1) ans[--l] = i;
		else ans[++r] = i;
	}
	return ans;
}
vector<int> perm(int n)
{
	if (A) return solveA(n);
	if (B) return solveB(n);
	vector<int> ans(n);
	int l = 0,r = n - 1,res = n - 1;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (!query(0, mid)) l = mid + 1;
		else r = mid - 1,res = mid;
	}
	int L = res,R = res;
	ans[res] = 0;
	for (int i = 1,tmp; i < n; i = tmp)
	{
		if (query(0, R) > i)
		{
			l = 0; r = L - 1; res = -1;
			while (l <= r)
			{
				int mid = (l + r) >> 1,x = query(mid, R);
				if (x > i) l = mid + 1,res = mid,tmp = x;
				else r = mid - 1;
			}
			assert(res != -1);
			ans[res] = i;
			for (int j = res + 1; j < L; ++j) s.push(j);
			for (int j = i + 1; j < tmp; ++j) ans[s.top()] = j,s.pop();
			L = res;
			continue;
		}
		l = R + 1; r = n - 1; res = -1;
		while (l <= r)
		{
			int mid = (l + r) >> 1,x = query(L, mid);
			if (x > i) r = mid - 1,res = mid,tmp = x;
			else l = mid + 1;
		}
		assert(res != -1);
		ans[res] = i;
		for (int j = R + 1; j < res; ++j) s.push(j);
		for (int j = i + 1; j < tmp; ++j) ans[s.top()] = j,s.pop();
		R = res;
	}
	return ans;
}
