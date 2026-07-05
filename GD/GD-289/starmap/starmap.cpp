#include<bits/stdc++.h>
#include "starmap.h"
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
vector<int> G[10],fnl[110];
int idcnt=-1,id[10][10],fn[110],fcnt,pop[1<<16],a[10],acnt;
short dis[1<<28];
queue<int> q,Q;
void init(int c,int t){
	mem(dis,-1);
	for(int i=1;i<(1<<16);++i) pop[i]=pop[i>>1]+(i&1);
	return ;
}
int popc(int x) {return (x<(1<<16) ? pop[x] : pop[x&65535]+pop[x>>16]);}
void find_path(int S){
	if(!dis[S]) return ;
	for(int i=1;i<=fcnt;++i)
		if((~dis[S^fn[i]]) && dis[S^fn[i]]<dis[S]) {find_path(S^fn[i]),invert(fnl[i]);return ;}
	return ;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=0;i<10;++i) G[i].clear();
	idcnt=-1,fcnt=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j) id[i][j]=++idcnt;
	int stS=0;
	for(int i=0;i<m;++i) stS|=(1<<id[u[i]][v[i]]);
	dis[stS]=0,q.push(stS),Q.push(stS);
	for(int S=0;S<(1<<n);++S){
		if(pop[S]^k) continue;
		acnt=0,++fcnt,fn[fcnt]=0,fnl[fcnt].clear();
		for(int i=0;i<n;++i)
			if((S>>i)&1) a[++acnt]=i+1,fnl[fcnt].ZPB(i+1);
		for(int i=1;i<=k;++i)
			for(int j=i+1;j<=k;++j) fn[fcnt]|=(1<<id[a[i]][a[j]]);
	}
	int ans=-1,choS=-1;
	while(q.size()){
		int S=q.front();
		q.pop();
		if(ans<popc(S)) ans=popc(S),choS=S;
		if(dis[S]==p) continue;
		for(int i=1;i<=fcnt;++i){
			if(~dis[S^fn[i]]) continue;
			dis[S^fn[i]]=dis[S]+1,q.push(S^fn[i]),Q.push(S^fn[i]);
		}
	}
	report(ans);
	find_path(choS);
	while(Q.size()) dis[Q.front()]=-1,Q.pop();
	return ;
}
