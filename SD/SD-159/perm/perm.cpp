#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ppc __builtin_popcount
#define PII pair<int,int>
using namespace std;
const int N = 30005;
int ls[N],rs[N];
void init(int c,int t)
{
	return;
}
std::vector<int>perm(int n)
{
	memset(ls,0,sizeof ls);
	memset(rs,0,sizeof rs);
	vector<int>ans;
	for (int i = 0; i <= n; i++)
		ans.push_back(0);
	int p = n;
	for (int i = 2; i <= n; i++)
	{
		rs[i] = query(i-1,n-1);
		if (rs[i] == 0)
		{
			p = i-1;
			break;
		}
	}
	for (int i = max(1,p); i < n; i++)
		ls[i] = query(0,i-1);
	rs[1] = n,ls[n] = n;
	ans[1] = rs[2];
	ans[n] = ls[n-1];
	int l = p,r = p;
	int cnt = 1;
	queue<int>q;
	while (cnt <= n-1)
	{
		if (rs[l] > cnt)
		{
			for (int i = r+1; i <= n; i++)
			{
				if (ls[i] > cnt)
				{
					ans[i] = cnt;
					cnt++;
					r = i;
					int mn = min(rs[l],ls[r]);
					for (int j = cnt; j < mn; j++)
						ans[q.front()] = j,q.pop();
					cnt = mn;
					break;
				}
				else q.push(i);
			}
		}
		else
		{
			for (int i = l-1; i >= 1; i--)
			{
				if (rs[i] > cnt)
				{
					ans[i] = cnt;
					cnt++;
					l = i;
					int mn = min(rs[l],ls[r]);
					for (int j = cnt; j < mn; j++)
						ans[q.front()] = j,q.pop();
					cnt = mn;
					break;
				}
				else q.push(i);
			}
		}
	}
	vector<int>ret;
	for (int i = 1; i <= n; i++)
		ret.push_back(ans[i]);
	return ret;
}
// -std=c++14 -Wall -Wextra -Wconversion -Wshadow -Wl,--stack=998244353
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
0 1
10
3 5 6 7 4 1 8 9 2 0 
*/
