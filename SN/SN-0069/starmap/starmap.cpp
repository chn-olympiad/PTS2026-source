#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int test_id,sum[1<<18],e[505][505],ppc[1<<18],d[505];

void init(int c,int t)
{
	test_id = c;
    return;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	if (test_id <= 4)
	{
		for (int i = 1;i <= n;i++) d[i] = 0;
		for (int i = 0;i < n;i++)
		{
			for (int j = 0;j < n;j++) e[i][j] = 0;
		}
		for (int i = 0;i < m;i++) e[u[i]-1][v[i]-1] = e[v[i]-1][u[i]-1] = 1;
		vector<vector<int> > q;
		int ans = m;
		while (true)
		{
			for (int i = 0;i < (1<<n);i++) sum[i] = 0;
			for (int i = 0;i < n;i++)
			{
				for (int j = i+1;j < n;j++) if (e[i][j]) sum[(1<<i)|(1<<j)]++;
			}
			for (int i = 0;i < n;i++)
			{
				for (int j = 0;j < (1<<n);j++)
				{
					if ((j>>i)&1) sum[j] += sum[j^(1<<i)];
				}
			}
			int val,mn = 1e9;
			for (int i = 0;i < (1<<n);i++)
			{
				if (__builtin_popcount(i) == k)
				{
					if (sum[i] < mn)
					{
						mn = sum[i];
						val = i;
					}
				}
			}
			if (mn >= k*(k-1)/2-mn) break;
			ans += k*(k-1)/2-2*mn;
			vector<int> tmp;
			for (int i = 0;i < n;i++)
			{
				if (val>>i) tmp.push_back(i+1);
			}
			q.push_back(tmp);
			for (int i:tmp)
			{
				for (int j:tmp)
				{
					if (i == j) continue;
					e[i-1][j-1] = 1-e[i-1][j-1];
				}
			}
		}
		report(ans);
	}
	else if (test_id <= 7)
	{
		for (int i = 1;i <= n;i++) d[i] = 0;
		for (int i = 1;i <= n;i++)
		{
			for (int j = 1;j <= n;j++) e[i][j] = 0;
		}
		for (int i = 0;i < m;i++) d[u[i]]++,d[v[i]]++,e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
		int ans = 0;
		for (int i = 1;i <= n;i++)
		{
			ans += n-1-(d[i]%2 != (n-1)%2);
		}
		ans /= 2;
		report(ans);
		for (int i = 1;i <= n;i++)
		{
			int need = n-1-(d[i]%2 != (n-1)%2);
			int lst = -1;
			for (int j = 1;j <= n;j++)
			{
				if (i == j || e[i][j] == 1) continue;
				if (lst == -1) lst = j;
				else
				{
					vector<int> tmp{i,lst,j};
					invert(tmp);
					d[i] += 2;
					e[i][lst] = e[lst][i] = e[i][j] = e[j][i] = 1;
					d[lst]++,d[j]++;
					if (e[lst][j] == 1)
					{
						e[lst][j] = e[j][lst] = 0;
						d[lst]--,d[j]--;
					}
					else
					{
						e[lst][j] = e[j][lst] = 1;
						d[lst]++,d[j]++;
					}
					lst = -1;
				}
			}
		}
	}
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
starmap.exe
*/
