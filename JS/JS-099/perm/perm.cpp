#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int t,int c){return ;}
int N,a[30005],h[30005];
int qian(int x)
{
	if(x==N-1) return 0;
	return query(x+1,N-1);
}
int hou(int x)
{
	if(x==0) return 0;
	return query(0,x-1);
}
vector<int> getans()
{
	vector<pair<int,int>> pos;
	for(int i=0;i<N;i++) if(a[i]!=-1) pos.emplace_back(i,a[i]),h[a[i]]=1;
	vector<pair<int,pair<int,int>>> v;
	for(int i=1;i<pos.size();i++) v.emplace_back(max(pos[i-1].second,pos[i].second),make_pair(pos[i-1].first+1,pos[i].first-1));
	int tot=N-1;
	sort(v.begin(),v.end(),greater<pair<int,pair<int,int>>>());
	for(auto p:v) for(int i=p.second.first;i<=p.second.second;i++)
	{
		while(h[tot]) --tot;
		a[i]=tot;h[tot]=1;
	}
	vector<int> res;
	for(int i=0;i<N;i++) res.emplace_back(a[i]);
	return res;
}
vector<int> perm(int n)
{
	for(int i=0;i<n;i++) a[i]=-1,h[i]=0;
	N=n;int lst=a[0]=qian(0),pos0;
	if(a[0]!=0) for(int i=1;i<n;i++)
	{
		int nw=qian(i);
		if(nw!=lst) lst=a[i]=nw;
		if(nw==0)
		{
			pos0=i;
			break;
		}
	}
	else pos0=0;
	if(pos0==n-1) return getans();
	lst=a[n-1]=hou(n-1);
	for(int i=n-2;i>pos0;i--)
	{
		int nw=hou(i);
		if(nw!=lst) lst=a[i]=nw;
	}
	return getans();
}