#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
vector<int> v;
vector<int> perm(int n)
{
	v.clear();
	for(int i=0;i<n;i++) v.push_back(-1);
	if(C<=3)
	{
		int q[15][15];
		for(int i=0;i<n;i++)
			v[i]=i;
		for(int i=0;i<n;i++)
			for(int j=i;j<n;j++)
				q[i][j]=query(i,j);
		int s=1;
		for(int i=1;i<=n;i++)
			s=s*i;
		s++;
		bool t[15];
		while(s--)
		{
			bool pd=1;
			for(int i=0;i<n;i++)
			{
				for(int j=i;j<n;j++)
				{
					memset(t,0,sizeof t);
					for(int k=i;k<=j;k++)
						t[v[k]]=1;
					int tmp=0;
					for(int k=0;k<n;i++)
						if(!t[k]){tmp=k;break;}
					if(tmp!=q[i][j]){pd=0;break;}
				}
				if(!pd) break;
			}
			if(pd) return v;
			next_permutation(v.begin(),v.end());
		}
	}
	else if(C==11 || C==12)
	{
		int p;
		for(int i=n-2;i>=0;i--)
		{
			int t=query(0,i);
			v[i+1]=t;
			if(!t) {p=i+1;break;}
		}
		for(int i=1;i<=p;i++)
		{
			int t=query(i,n-1);
			v[i-1]=t;
		}
		return v;
	}
	else if(C==9 || C==10)
	{
		int pre=1;
		bool vis[30005];
		memset(vis,0,sizeof vis);
		for(int i=1;i<n;i++)
		{
			int t=query(0,i);
			if(t>pre) v[i]=pre,vis[pre]=1; 
			pre=t;
		}
		int p=1;
		for(int i=1;i<=n;i++)
			if(v[i]==-1)
				for(;p<n;p++)
					if(!vis[p]){v[i]=p,vis[p]=1;break;}
		return v;
	}
	for(int i=0;i<n;i++) v[i]=i;
	return v;
}
void init(int c,int t)
{
	C=c;
	return ;
}
