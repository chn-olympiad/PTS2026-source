#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){}
vector<int> perm(int n){
	vector<int> pre(n,0),suf(n,0);
	pre[n-1]=suf[0]=n;
	pre[n-2]=query(0,n-2);
	suf[1]=query(1,n-1);
	int p0=0;
	while(suf[p0+1])++p0,suf[p0+1]=query(p0+1,n-1);
	for(int i=n-3;i>=p0;--i)pre[i]=query(0,i);
	vector<int> res(n,-1),vis(n,0);
	res[p0]=0;
	for(int cur=0,i=0;i<n;++i){
		if(pre[i]>cur)res[i]=cur,cur=pre[i];
	}
	for(int cur=0,i=n-1;i>=0;--i){
		if(suf[i]>cur)res[i]=cur,cur=suf[i];
	}
	set<int> S;
	for(int i=0;i<n;++i){
		if(~res[i])vis[res[i]]=1;
		else S.insert(i);
	}
	for(int i=0,pt=0,st=n-1;i<n;++i){
		if(vis[i])continue;
		while(pt<n-1&&i>pre[pt+1])++pt;
		while(st>0&&i>suf[st-1])--st;
		auto it=S.lower_bound(st);
		res[*it]=i;
		S.erase(*it);
	}
	return res;
}
