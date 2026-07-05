#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int id,T,q[105][105],q2[300005],flags[300005],ans[300005],p[15],fl[15],flag;
void init(int c, int t){id=c;T=t;return;}
int query(int l,int r);
void dg(int x,int n)
{
	if(flag) return;
	if(x==n+1)
	{
		int fl2[15];
		for(int i=1;i<=n;i++){
			int mex=0;
			for(int i=0;i<n;i++) fl2[i]=0;
			for(int j=i;j<=n;j++){
				fl2[p[j]]=1;
				if(mex==p[j])
				{
					while(mex<n&&fl2[mex]) mex++;
				}
				if(mex!=q[i][j]) return;
			}
		}
		for(int i=1;i<=n;i++) ans[i]=p[i];
		flag=1;
		return;
	}
	for(int i=0;i<n;i++){
		if(!fl[i])
		{
			p[x]=i,fl[i]=1;
			dg(x+1,n);
			fl[i]=0;
		}
	}
}
vector<int>perm(int n) 
{
	if(id<=3)
	{
		flag=0;
		for(int i=1;i<=n;i++)
			for(int j=i;j<=n;j++)
				q[i][j]=query(i-1,j-1);
		dg(1,n);
	}else if(id<=8){
		for(int i=1;i<=n;i++) ans[i]=-1;
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++) q[i][j]=query(i-1,j-1);
		}
		for(int i=1;i<=n;i++){
			if(i>1&&q[i][n]!=q[i-1][n]) ans[i-1]=q[i][n],flags[q[i][n]]=1;
			for(int j=i+1;j<=n;j++){
				if(q[i][j]!=q[i][j-1]) ans[j]=q[i][j-1],flags[q[i][j-1]]=1;
			}
		}
		int j=0;
		for(int i=1;i<=n;i++){
			if(ans[i]==-1)
			{
				while(flags[j]) j++;
				ans[i]=j,flags[j]=1;
			}
		}
		for(int i=0;i<=n;i++) flags[i]=0;
	}else{
		for(int i=1;i<=n;i++) ans[i]=-1;
		ans[0]=0;
		for(int i=1;i<=n;i++){
			q2[i]=query(0,i-1);
		}
		for(int i=2;i<=n;i++){
			if(q2[i]!=q2[i-1]) ans[i]=q2[i-1],flags[q2[i-1]]=1;
		}
		int j=0;
		for(int i=1;i<=n;i++){
			if(ans[i]==-1)
			{
				while(flags[j]) j++;
				ans[i]=j,flags[j]=1;
			}
		}
		for(int i=0;i<=n;i++) flags[i]=0;
	}
	std::vector<int>res;
	for(int i=1;i<=n;i++){
		res.emplace_back(ans[i]);
	}
	return res;
}
/*
0 1
10
4 5 3 7 6 9 1 2 0 8
4 2 3 5 6 7 1 9 0 8

0 10
10
5 3 7 6 9 0 1 2 8 4
10
5 3 6 7 9 0 1 2 8 4
10
5 3 6 7 9 0 1 2 8 4
10
5 3 6 7 9 0 1 2 8 4
10
5 7 9 0 3 6 1 2 8 4
10
5 7 9 0 1 3 6 2 8 4
10
5 9 0 1 2 3 6 7 8 4
10
5 7 9 0 1 2 8 3 6 4
10
5 3 6 7 9 0 1 2 8 4
10
5 3 6 7 9 0 1 2 8 4
*/
