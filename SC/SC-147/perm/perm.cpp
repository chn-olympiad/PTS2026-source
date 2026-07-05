#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N=3e4+10;
int a[N],vis[N],ls[N],pre[N],f[N];

void init(int c, int t) {
    return;
}

int find(int x)
{
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}

void cs(int x)
{
	f[x]=x+1;
	return ;
}

std::vector<int> perm(int n) {
	int fr=0;
	for(int i=0;i<=n+1;i++) pre[i]=ls[i]=a[i]=-1,f[i]=i;
	for(int i=n-1;i>=0;i--) 
	{
		if(i==0) ls[i]=0;
		else ls[i]=query(0,i-1);
		if(ls[i]==0) 
		{
			fr=i;
			break;
		}
	}
	for(int i=fr-1;i>=0;i--) pre[i]=query(i+1,n-1);
	for(int i=0;i<fr;i++) 
	{
		if(i==0||pre[i]!=pre[i-1]) 
		{
			a[i]=pre[i];
			cs(a[i]);
		}
	}
	for(int i=fr+1;i<n;i++) 
	{
		if(i==n-1||ls[i]!=ls[i+1])
		{
			a[i]=ls[i];
			cs(a[i]);
		}
	}
	a[fr]=0;
	cs(0);
	for(int i=fr-1;i>=0;i--) 
	{
		if(a[i]==-1) a[i]=find(pre[i]),cs(find(pre[i])); 
	}
	for(int i=fr+1;i<n;i++) 
	{
		if(a[i]==-1) a[i]=find(ls[i]),cs(find(ls[i]));
	}
	vector <int > res;
	for(int i=0;i<n;i++) res.push_back(a[i]);
    return res;
}