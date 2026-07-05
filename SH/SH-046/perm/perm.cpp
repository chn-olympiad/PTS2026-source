#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define N 182376
void init(int c,int t){ }
int n,pre[N],suf[N];
int premin(int p){
	if(p==n-1)return 0;
	return query(p+1,n-1);
}
int sufmin(int p){
	if(p==0)return 0;
	return query(0,p-1);
}
vector<int> res;
bool up[N],uv[N];
int pos[N],lb[N],cnt;
inline bool cmpb(int x,int y){return lb[x]<lb[y];}
vector<int> perm(int _n){
	n=_n;
	int p;
	for(p=0;p<n;++p)if((pre[p]=premin(p))==0)break;
	for(int i=p+1;i<n;++i)pre[i]=0,suf[i]=sufmin(i);
	for(int i=0;i<=p;++i)suf[i]=0;
	res.resize(n);
	for(int i=0;i<n;++i)up[i]=uv[i]=0;
	uv[res[p]=0]=1,up[p]=1;
	uv[res[0]=pre[0]]=1,up[0]=1;
	uv[res[n-1]=suf[n-1]]=1,up[n-1]=1;
	for(int i=1;i<n;++i)if(pre[i-1]!=pre[i])uv[res[i]=pre[i]]=1,up[i]=1;
	for(int i=1;i<n;++i)if(suf[i-1]!=suf[i])uv[res[i-1]=suf[i-1]]=1,up[i-1]=1;
	cnt=0;
	for(int i=0;i<n;++i)if(!up[i])pos[++cnt]=i,lb[i]=max(pre[i],suf[i]);
	if(cnt){
		sort(pos+1,pos+cnt+1,cmpb);
		for(int i=0,j=0;i<n;++i)if(!uv[i])res[pos[++j]]=i;
	}
	return res;
}
