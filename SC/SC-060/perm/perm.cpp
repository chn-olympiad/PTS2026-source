/*
这辈子不想再写 ad-hoc了
两天 ad-hoc 和构造，不会。 
*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30030;
int a[N];
int sum[N];
int l[25][25];
vector<int>ans;
int m;
namespace sub1//exp:15pts
{
	void solve()
	{
		ans.clear();
		for(int i=0;i<m;i++)
		{
			a[i]=i;
		}
		for(int i=0;i<m;i++)
		{
			for(int j=i;j<m;j++)
			{
				l[i][j]=query(i,j);
			}
		}
		int r;
		do
		{
			for(int i=0;i<m;i++) sum[i]=0;
			r=0;
			for(int i=0;i<m;i++)
			{
				for(int j=i;j<m;j++)
				{
					sum[a[j]]++;
					while(sum[r])
					{
						r++;
					}
					if(l[i][j]!=r)
					{
						goto fail;
					}
				}
				for(int j=i;j<m;j++)
				{
					sum[a[j]]--;
				}
				r=0;
			}
			for(int i=0;i<m;i++)
			{
				ans.push_back(a[i]);
			}
			cerr<<ans.size()<<'\n';
			return;
			fail:;
		}while(next_permutation(a,a+m));
	}
}
int Q[N];
int vis[N],num,used[N],tot;
int nw[N];
namespace sub_A//exp:10pts
{
	void solve()
	{
		ans.clear();
		for(int i=0;i<m;i++)
		{
			Q[i]=query(0,i);
		}
		tot++;
		num++;
		vis[0]=num;
		used[0]=tot;
		nw[0]=0;
		int low=1;
		int l=0;
		int fil=1;
		for(int i=1;i<m;i++)
		{
			if(Q[i]>low)
			{
				nw[i]=low;
				used[low]=tot;
				low=Q[i];
				vis[i]=num;
			}
			while(used[fil]==tot)
			{
				fil++; 
			}
			while(l<i&&fil<Q[i])
			{
				if(vis[l]==num)
				{
					l++;
					continue;
				}
				vis[l]=num;
				nw[l]=fil;
				used[fil]=tot;
				fil++;
				while(used[fil]==tot)
				{
					fil++; 
				}
				l++;
			}
		}
		fil=m-1;
		for(int i=1;i<m;i++)
		{
			if(vis[i]==num) continue;
			while(used[fil]==tot)
			{
				fil--;
			}
			nw[i]=fil;
			used[fil]=tot;
		}
		for(int i=0;i<m;i++)
		{
			ans.push_back(nw[i]);
		}
		return;
	}
}
bool is_A;
void init(int c, int t){
	if(c>=9&&c<=10)
	{
		is_A=1;
	}
	return;
}
vector<int> perm(int n) {
	m=n;
    if(n<=25)
    {
    	sub1::solve();
    	return ans;
	}
	if(is_A)
	{
		sub_A::solve();
		return ans;
	}
	ans.clear();
	for(int i=0;i<m;i++)
	{
		ans.push_back(i);
	}
	return ans;
}