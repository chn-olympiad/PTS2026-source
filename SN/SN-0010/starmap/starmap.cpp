// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#include"starmap.h"
#define il inline
using namespace std;

constexpr int MAXN=505;
int c,n,m,k,p;
bitset<MAXN>g[MAXN],bs,tmp;
vector<int>D,E;
int ans;
il void dfs(int now,int lst){
	if(!lst){
		for(auto x:D) bs[x]=tmp[x]=1;
		for(int i=1;i<=n;i++){
			if(!bs[i]) continue;
			bs[i]=0;
			g[i]^=bs;
		}
		int res=0;
		for(int i=1;i<=n;i++) res+=g[i].count();
		if(res>ans){
			ans=res,E=D;
//			for(int i=1;i<=n;i++)
//				for(int j=1;j<=n;j++)
//					cerr<<"ij "<<i<<' '<<j<<' '<<g[i][j]<<'\n';
		}
		for(int i=1;i<=n;i++){
			if(!tmp[i]) continue;
			tmp[i]=0;
			g[i]^=tmp;
		}
		return;
	}
	for(int i=now;i<=n-lst+1;i++){
		D.push_back(i);
		dfs(i+1,lst-1);
		D.pop_back();
	}
}

void init(int c,int t){
	::c=c;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	::n=n,::m=m,::k=k,::p=p;
	for(int i=1;i<=n;i++) g[i].reset();
	for(int i=0;i<m;i++) g[u[i]].set(v[i]);
	ans=0;
	dfs(1,k);
//	cerr<<"ans "<<ans<<'\n';
//	for(auto x:E) cerr<<x<<' ';
//	cerr<<"\n";
	report(ans);
	invert(E);
}
