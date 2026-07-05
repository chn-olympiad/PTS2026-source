#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 3e4+10;
int p[N],ans[N],vis[N];
int f[N];
int find(int x)
{
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
void merge(int x,int y)
{
	int a=find(x);
	int b=find(y);
	f[a]=b;
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	for(int i=0;i<=n;i++) vis[i]=0;
	for(int i=0;i<=n;i++) ans[i]=-1,f[i]=i;
	int pos=0;
	p[1]=n;
	for(int i=2;i<=n;i++)
	{
		p[i]=query(i-1,n-1);
		if(p[i]==0)
		{
			pos=i-1;
			break;
		}
	}ans[pos]=0;merge(0,1);
//	for(int i=1;i<=n;i++)
//	{
//		cout<<p[i]<<' ';
//	}
//	cout<<'\n';
	for(int i=pos-1;i;i--)
	{
		if(p[i]>p[i+1])
		{
			ans[i]=p[i+1];
			merge(ans[i],ans[i]+1);
		}
	}
//	for(int i=1;i<=n;i++)
//	{
//		cout<<ans[i]<<' ';
//	}
//	cout<<'\n';	
//	int tot=0;
//	l=pos,r=pos;
	for(int i=pos;i<n;i++)
	{
		p[i]=query(0,i-1);
	}	
	p[n]=n;
//	p[pos]=query(0,pos-1);
	int tot=0;
	for(int i=pos+1;i<=n;i++)
	{
		if(p[i]>p[i-1])
		{
			ans[i]=p[i-1];
			vis[ans[i]]=i;
			merge(ans[i],ans[i]+1);
		}
	}
	for(int i=1;i<=n;i++)
	{
		if(ans[i]==-1)
		{
			int k=find(f[p[i]+1]);
			ans[i]=k;
			merge(k,k+1);
		}
	}
	vector<int> tmp;
	for(int i=1;i<=n;i++) tmp.push_back(ans[i]);
	return tmp;
}
/*

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
/*
 
*/


