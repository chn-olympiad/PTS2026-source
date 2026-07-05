#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=2e4+5;
int q[N][N];
vector<int> ans;
void init(int c,int t)
{
	return ;
}
vector<int> perm(int n)
{
	for(int l=0;l<n;l++)
	{
		for(int r=l;r<n;r++)
		q[l][r]=query(l,r);
	}
	ans.resize(n);
	for(int i=0;i<n;i++)	ans[i]=n;
	for(int i=0;i<n;i++)
	{
		if(q[i][i]!=0)
		ans[i]=0;
	}
	for(int i=0;i<n;i++)
	{
		if(ans[i]!=0)	continue;
		for(int j=i+1;j<n;j++)
		{
			if(q[i][j]==q[i][j-1]+1)	ans[j]=q[i][j]-1;
			else	break;
		}
		for(int j=i-1;j>=0;j--)
		{
			if(q[j][i]==q[j+1][i]+1)	ans[j]=q[j][i]-1;
			else	break;
		}
	}
	return ans;
}