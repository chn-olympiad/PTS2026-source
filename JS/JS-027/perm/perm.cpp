#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int tid,n;
void init(int _tid,int t)
{
	tid=_tid;
}
map<pair<int,int>,int> mp;
int ask(int l,int r)
{
	//~ assert(0<=l && l<=r && r<=n-1);
	if(l==0 && r==n-1) return n;
	if(mp.count({l,r})) return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
int ans[30020];
bool used[30020];
int lmt[30020];
int o[30020];
vector<int> perm(int N)
{
	n=N;
	memset(ans,-1,sizeof(ans));
	memset(used,0,sizeof(used));
	mp.clear();
	int res=0;
	for(int i=n-1;i>=0;i--) if(ask(0,i)==0){res=i+1;break;}
	ans[res]=lmt[res]=0;used[0]=true;
	for(int i=res+1,lst=ask(0,res);i<n;i++)
	{
		int cur=ask(0,i);
		lmt[i]=lst;
		if(cur!=lst) ans[i]=lst,used[lst]=true,lmt[i]=0;
		lst=cur;
	}
	for(int i=res-1,lst=ask(res,n-1);i>=0;i--)
	{
		int cur=ask(i,n-1);
		lmt[i]=lst;
		if(cur!=lst) ans[i]=lst,used[lst]=true,lmt[i]=0;
		lst=cur;
	}
	//~ for(int i=0;i<n;i++) printf("%d ",ans[i]);printf("\n");
	for(int i=0;i<n;i++) o[i]=i;
	sort(o,o+n,[](const int x,const int y){return lmt[x]>lmt[y];});
	for(int i=0,j=n-1;i<n;i++)
	{
		if(ans[o[i]]!=-1) continue;
		while(j>=0 && used[j]) j--;
		ans[o[i]]=j;
		used[j]=true;
	}
	vector<int> vec;vec.clear();
	for(int i=0;i<n;i++) vec.push_back(ans[i]);
	return vec;
}
