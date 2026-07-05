#include<bits/stdc++.h>
#include "starmap.h"
#define N 25
using namespace std;
int C,a[N],t,ans[505],f[505][505];
void init(int c,int t){
	C=c;return;
}
vector<int>gzq[200005];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(k==3){
		for(int i=1;i<=n;++i){
			for(int j=1;j<=n;++j)f[i][j]=0;
		}
		int lxy=0,mx=m;
		for(int i=0;i<u.size();++i)f[u[i]][v[i]]=f[v[i]][u[i]]=1;
		for(int i=1;i<=n;++i){
			int x=0,y=0;
			for(int j=1;j<=n;++j){
				if(i==j||f[i][j])continue;
				if(!x)x=j;
				else if(!y){
					y=j;
					//cout<<i<<" "<<x<<" "<<y<<'\n';
					gzq[++lxy]={i,x,y};
					mx-=f[i][x]+f[i][y]+f[x][y];
					f[i][x]^=1;f[i][y]^=1;f[x][y]^=1;
					f[x][i]^=1;f[y][i]^=1;f[y][x]^=1;
					mx+=f[i][x]+f[i][y]+f[x][y];
					x=y=0;
				}
			}
		}
		report(mx);
		for(int i=1;i<=lxy;++i)invert(gzq[i]);
		return;
	}
	for(int i=0;i<n;++i)a[i]=0;
	for(int i=0;i<u.size();++i)u[i]--,v[i]--,a[u[i]]|=(1<<v[i]),a[v[i]]|=(1<<u[i]);
	for(int i=1;i<=t;++i)ans[i]=0;t=0;
	int mx=m;
	while(1){
		int f=0;
		for(int i=0;i<(1<<n);++i){
			if(__builtin_popcount(i)!=k)continue;
			int cnt=0;
			for(int j=0;j<n;++j){
				if((i>>j)&1)cnt+=__builtin_popcount(i&a[j]);
			}
			if(cnt<k*(k-1)/2-cnt){
				for(int j=0;j<n;++j){
					if((i>>j)&1)a[j]^=i^(1<<j);
				}
				f=1;ans[++t]=i;
				mx+=k*(k-1)/2-cnt*2;
			}
		}
		if(!f)break;
	}
	report(mx);
	//cout<<mx<<'\n';
	for(int i=1;i<=t;++i){
		vector<int>qwq;
		for(int j=0;j<n;++j)if((ans[i]>>j)&1)qwq.push_back(j+1);
		//for(int v:qwq)cout<<v<<" ";cout<<'\n';
		invert(qwq);
	}
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
