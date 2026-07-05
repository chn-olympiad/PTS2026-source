#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int M=30010;
int fa[M];
int find(int x){if(fa[x]!=x)fa[x]=find(fa[x]);return fa[x];}
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
	vector<int> a(n),b(n),l(n),r(n),f(n),p(n),q(n);
	vector<pair<int,int> > v[M];
	for(int i=0;i<=n-2;++i)b[i+1]=query(0,i);
	b[0]=0;
	for(int i=1;i<=n-1;++i)a[i-1]=query(i,n-1);
	a[n-1]=0;
	
	for(int i=0;i<n;++i)l[i]=0,r[i]=n-1,f[i]=0;
	for(int i=0;i<n;++i)
	{
		if(i==0||a[i]!=a[i-1])l[a[i]]=r[a[i]]=i;
		r[a[i]]=min(r[a[i]],i);
		if(i+1<n&&a[i]>0)f[a[i]-1]=max(f[a[i]-1],i+1);
	}
	for(int i=n-2;i>=0;--i)f[i]=max(f[i],f[i+1]);
	for(int i=0;i<n;++i)l[i]=max(l[i],f[i]);
	
	for(int i=0;i<n;++i)f[i]=n-1;
	for(int i=n-1;i>=0;--i)
	{
		if(i==n-1||b[i]!=b[i+1])l[b[i]]=r[b[i]]=i;
		l[b[i]]=max(l[b[i]],i);
		if(b[i]>0&&i>0)f[b[i]-1]=min(f[b[i]-1],i-1);
	}
	for(int i=n-2;i>=0;--i)f[i]=min(f[i],f[i+1]);
	for(int i=0;i<n;++i)r[i]=min(r[i],f[i]);
	
	for(int i=0;i<n;++i)fa[i]=i,v[i].clear();
	for(int i=0;i<n;++i)v[r[i]].push_back({l[i],i});
	for(int i=0;i<n;++i)sort(v[i].begin(),v[i].end());
	for(int i=0;i<n;++i)
	{
		for(auto y:v[i])
		{
//			int x=y.first,k=x;
//			while(x<n&&f[x]!=x)x=f[x];
//			while(k<n&&f[k]!=x)
//			{
//				k=f[k];
//				f[k]=x;
//			}
//			f[y.first]=x;
			int x=find(y.first);
			q[x]=y.second;
			fa[x]=x+1;
		}
	}
//	for(int i=0;i<n;++i)cout<<q[i]<<' ';
//	cout<<'\n';
//	for(int i=0;i<n;++i)
//	{
//		cout<<l[i]<<' '<<r[i]<<'\n';
//	}
	
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
	return q;
}
