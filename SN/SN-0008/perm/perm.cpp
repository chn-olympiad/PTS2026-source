#include "perm.h"
#include<bits/stdc++.h>
int cid,T;
void init(int c,int t){
	cid=c,T=t;return ;
}
const int N=3e4+10,inf=1e9+7;
int p[N],vis[N],suf[N],pre[N],n;
int L[N],R[N];
std::map<std::pair<int,int>,int >mp;
int myquery(int l,int r){
	if(l==0&&r==n-1)return n;
	if(mp.find(std::make_pair(l,r))!=mp.end())return mp[std::make_pair(l,r)];
	int x=query(l,r);
	mp[std::make_pair(l,r)]=x;
	return x;
}
std::vector<int> perm(int nn){
    n=nn;memset(p,-1,sizeof(p));
    memset(vis,0,sizeof(vis));mp.clear();
    int lst=0,pos=0;
    for(int i=n-1;i>=0;i--){
    	int x=myquery(0,i);
    	if(x==0){pos=i+1;break;}
	}
	p[pos]=0;vis[0]=1;
	lst=myquery(0,pos);
    for(int i=pos+1;i<n;i++){
    	int x=myquery(0,i);
    	if(x>lst){
    		p[i]=lst;
    		vis[lst]=1;
    		lst=x;
		}
	}
	lst=myquery(pos,n-1);
	for(int i=pos-1;i>=0;i--){
		int x=myquery(i,n-1);
		if(x>lst){
			p[i]=lst;
			vis[lst]=1;
			lst=x;
		}
	}
	for(int i=0;i<n;i++){
		if(!i)pre[i]=inf;
		else pre[i]=pre[i-1];
		if(p[i]!=-1)pre[i]=std::min(pre[i],p[i]);
	}
	for(int i=n-1;i>=0;i--){
		if(i==n-1)suf[i]=inf;
		else suf[i]=suf[i+1];
		if(p[i]!=-1)suf[i]=std::min(suf[i],p[i]);
	}
	int tp=0;
	for(int i=pos+1;i<n;i++)
	if(p[i]==-1){
		while(tp+1<n&&(vis[tp]||suf[i]>tp))++tp;
		p[i]=tp;vis[tp]=1;
	}
	tp=0;
	for(int i=pos-1;i>=0;i--)
	if(p[i]==-1){
		while(tp+1<n&&(vis[tp]||pre[i]>tp))++tp;
		p[i]=tp;vis[tp]=1;
	}
   	std::vector<int>ans;ans.clear();
   	for(int i=0;i<n;i++)ans.push_back(p[i]);
   	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
g++ grader.cpp template_perm.cpp -o template_perm -std=gnu++14 -O2 -static
*/
