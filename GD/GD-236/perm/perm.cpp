#include "perm.h"

void init(int c, int t)
{
	return ;
}
#include<bits/stdc++.h>
std::vector<int> perm(int n)
{
	using namespace std;
	const int N=6e4+5;
	int pre[N],suf[N];
	for(int i=0;i<n;i++)pre[i]=suf[i]=n;
	int pos0=0;
	for(int i=0;i<n;i++)
	{
		pre[i]=query(i+1,n-1);
		if(!pre[i])
		{
			pos0=i;
			break;
		}
	}
	for(int i=n-1;i>pos0;i--)suf[i]=query(0,i-1);
	int f[N],g[N];
	for(int i=0;i<n;i++)f[i]=g[i]=-1;
	for(int i=0;i<n;i++)
	{
		if(i==0)f[pre[i]]=i;
		else if(pre[i]!=pre[i-1])f[pre[i]]=i;
	}
	for(int i=n-1;i>=0;i--)
	{
		if(i==n-1)g[suf[i]]=i;
		else if(suf[i]!=suf[i+1])g[suf[i]]=i;
	}
	int pos[N];
	stack<int> st;
	while(!st.empty())st.pop();
	int L=pos0,R=pos0;
	for(int i=1;i<n;i++)
	{
		if(f[i]!=-1)
		{
			pos[i]=f[i];
			while(L>f[i])
			{
				L--;
				if(L!=f[i])st.push(L);
			}
		}
		else if(g[i]!=-1)
		{
			pos[i]=g[i];
			while(R<g[i])
			{
				R++;
				if(R!=g[i])st.push(R);
			}
		}
		else pos[i]=st.top(),st.pop();
	}
	vector<int> ans;
	ans.resize(n);
	pos[0]=pos0;
	for(int i=0;i<n;i++)ans[pos[i]]=i;
	return ans;
}
