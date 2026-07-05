#include "perm.h"
#include<bits/stdc++.h>
#define ask(l,r) query(l-1,r-1)
using namespace std;
const int N=3e4+10;
int c;
int f[N],g[N];
vector<int>ans,e;
set<int>s,x,y;
void init(int C,int t)
{
	c=C;
    return;
}
vector<int>perm(int n)
{
	ans.resize(n+1,-1),e.clear();
	s.clear(),x.clear(),y.clear();
	for(int i=0;i<n;i++)
		s.insert(i),x.insert(i+1);
	for(int i=1;i<=n;i++)
		f[i]=ask(1,i),g[i]=ask(i,n);
	for(int i=2;i<=n;i++)
	{
		if(f[i]>f[i-1])
		{
			ans[i]=f[i-1];
			x.erase(i),s.erase(f[i-1]);
		}
//		for(int j=1;j<=n;j++)
//			cout<<ans[j]<<' ';
//		cout<<endl;
	}
	for(int i=n-1;i>=1;i--)
	{
		if(~ans[i])continue;
		if(g[i]>g[i+1])
		{
			ans[i]=g[i+1];
			x.erase(i),s.erase(g[i+1]);
		}
//		for(int j=1;j<=n;j++)
//			cout<<ans[j]<<' ';
//		cout<<endl;
	}
//	cout<<x.size()<<' '<<s.size()<<endl;
//	for(int i:y)
//		if(!x.count(i))
//			x.erase(i);
	while(!s.empty())
	{
		int k=*s.begin();
		s.erase(s.begin());
		ans[*x.begin()]=k;
		x.erase(x.begin());
	}
	for(int i=1;i<=n;i++)
		e.push_back(ans[i]);
//	for(int j=1;j<=n;j++)
//		cout<<ans[j]<<' ';
	return e;
}
/*
0 1
6
4 2 3 5 0 1
*/
