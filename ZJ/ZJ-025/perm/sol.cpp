#include"perm.h"
#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
typedef pair<int,int>pii;
const int N=3e4+5;
void init(int c,int t){}
int a[N],vis[N];
vector<pii>vec;
vector<int>perm(int n)
{
	for(int i=0;i<n;++i)a[i]=-1,vis[i]=0;
	int p=n-1,lst=n;
	while(1)
	{
		int r=p?query(0,p-1):0;
		if(r<lst)lst=r,a[p]=r;
		if(!r)break;
		--p;
	}
	lst=n;
	for(int i=0;i<p;++i)
	{
		int r=query(i+1,n-1);
		if(r<lst)lst=r,a[i]=r;
	}
	for(int i=0;i<n;++i)if(~a[i])vis[a[i]]=1;
	vec.clear();
	for(int i=n-1,lst=-1;i>p;--i)
		if(~a[i])lst=a[i];
		else vec.push_back({lst,i});
	for(int i=0,lst=-1;i<p;++i)
		if(~a[i])lst=a[i];
		else vec.push_back({lst,i});
	sort(vec.begin(),vec.end(),[=](pii x,pii y){return x.first>y.first;});
	int nw=n-1;
	for(auto [u,v]:vec)
	{
		while(vis[nw])--nw;
		a[v]=nw--;
	}
	vector<int>res;
	for(int i=0;i<n;++i)res.push_back(a[i]);
	return res;
}
