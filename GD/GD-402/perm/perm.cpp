#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int a[100005];
std::vector<int>ans;
struct node
{
	int pos,num;
}b[100005];
bool vis[100005];
int tot;
int c[100005],cnt;
bool cmp(node p, node q)
{
	return p.num<q.num;
}
std::vector<int> perm(int n)
{
	for(int i =0; i < n; i++ )
	{
		a[i]=-1;
		vis[i]=0;
	}
	int la=99999;
	int i;
	
	for(i = 1; i < n; i++ )
	{
		int lll=query(i,n-1);
//		cout<<i<<" "<<n-1<<" "<<lll<<endl;
		if(lll!=la)
		{
			a[i-1]=lll;
		}
		la=lll;
		if(lll==0)
		{
			break;
		}
	}
	if(i==n)
	{
		a[i-1]=0;
	}
	
	la=99999;
	for(int j = n-2; j >= i-1; j-- )
	{
		int lll=query(0,j);
		if(lll!=la)
		{
			a[j+1]=lll;
		}
		la=lll;
	}
	tot=0;
	for(int i =0; i < n; i++ )
	{
		if(a[i]!=-1)
		{
			tot++;
			b[tot].pos=i;
			b[tot].num=a[i];
			vis[a[i]]=1;
		}
	}
	cnt=0;
	for(int i = 0; i < n; i++ )
	{
		if(!vis[i])
		{
			
			cnt++;
			c[cnt]=i;
		}
		 
	}
	sort(b+1,b+tot+1,cmp);
	int l=b[1].pos,r=b[1].pos;
	int hhh=1;
	for(int i = 2; i <= tot; i++ )
	{
		if(b[i].pos<l)
		{
			while(l>b[i].pos)
			{
				l--;
				if(l==b[i].pos)break;
				a[l]=c[hhh];
				hhh++;
			}
		}
		else
		{
			while(r<b[i].pos)
			{
				r++;
				if(r==b[i].pos)break;
				a[r]=c[hhh];
				hhh++;
			}
		}
	}
	ans.clear();
	for(int i = 0; i < n; i++ )
	{
		ans.push_back(a[i]);
	}
	return ans;
}
void init(int c, int t)
{
	return;
}
