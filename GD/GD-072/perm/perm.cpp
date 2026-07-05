#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N=30010;
vector<int> a;
bool vis[N];
void init(int c,int t){}
vector<int> perm(int n)
{
	a.clear();
	for(int i=0;i<n;i++) a.push_back(-1);
	int lst=n,p=-1;
	for(int i=1;i<n;i++)
	{
		int x=query(i,n-1);
		if(x<lst) a[i-1]=lst=x;
		if(x==0)
		{
			p=i-1;
			break;
		}
	}
	if(p==-1) p=n-1,a[n-1]=0;
//	for(int i:a) cout<<i<<" ";
//	cout<<endl;
//	cout<<p<<endl;
	lst=query(0,p);
	for(int i=p+1;i<n;i++)
	{
		int x;
		if(i==n-1) x=n;
		else x=query(0,i);
		if(x>lst)
		{
			a[i]=lst;
			lst=x;
		}
	}
	for(int i=0;i<n;i++) vis[i]=0;
	for(int i=0;i<n;i++)
	{
		if(a[i]>=0) vis[a[i]]=1;
	}
	int ll=p-1,lr=p,rl=p,rr=p+1;
	while(ll>=0&&a[ll]<0) ll--;
	while(rr<n&&a[rr]<0) rr++;
	for(int i=0;i<n;i++)
	{
		if(vis[i]) continue;
		while(lr>0&&ll+1==lr)
		{
			lr--,ll--;
			while(ll>=0&&a[ll]<0) ll--;
		}
		while(rl<n-1&&rl+1==rr)
		{
			rl++,rr++;
			while(rr<n&&a[rr]<0) rr++;
		}
		if(ll>=0&&(rr>=n||a[ll]<a[rr])) a[--lr]=i;
		else a[++rl]=i;
	}
//	for(int i:a) cout<<i<<" ";
//	cout<<endl;
	return a;
}
/*
0 1
10
8 6 4 7 5 1 3 9 2 0

*/
