#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
//4<=n<=500
//0<=m<=n*(n-1)/2
//2<=k<=n-2
//n*(n-1)/2<=p
//1<=t<=10
void init(int c,int t){
	assert(c>=0&&t>=0);
}
int deg[505],d0[505],pp[505];
bool m1[505][505],m2[505][505],cc[505];
bitset<505>mp[505],cz[505];
inline bool test(int u,int v){
	return mp[u][v]^mp[v][u];
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	assert(p>=n*(n-1)/2);
	for(int i=1;i<=n;++i)deg[i]=0,mp[i].reset(),cz[i].reset();
	memset(m1,0,sizeof(m1));
	memset(m2,0,sizeof(m2));
	for(int i=0;i<m;++i){
		++deg[u[i]],++deg[v[i]];
		m1[u[i]][v[i]]^=1,m1[v[i]][u[i]]^=1;
	}
	int N=n*(n-1)/2;
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){
		if(i!=j)m2[i][j]=1;
	}
	if(k%4==2);
	else if(k%4==0){
		if((N+m)%2)m2[1][2]^=1,m2[2][1]^=1;
	}else{
		int D=0;
		for(int i=1;i<=n;++i)if((deg[i]+n-1)%2)d0[++D]=i;
		for(int i=1;i<=D;i+=2){
			int u=d0[i],v=d0[i+1];
			m2[u][v]^=1,m2[v][u]^=1;
		}
		if(k%4==3);
		else{
			if((N-D/2+m)%2){
				if(D==0){
					m2[1][2]^=1,m2[2][1]^=1;
					m2[1][3]^=1,m2[3][1]^=1;
					m2[2][3]^=1,m2[3][2]^=1;
				}else{
					int u=d0[1],v=d0[2],w=1;
					while(w==u||w==v)++w;
					m2[u][v]^=1,m2[v][u]^=1;
					m2[u][w]^=1,m2[w][u]^=1;
					m2[v][w]^=1,m2[w][v]^=1;
				}
			}
		}
	}
	int ans=0;
	for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
		ans+=m2[i][j];
		mp[i][j]=m1[i][j]^m2[i][j];
	}
	report(ans);
	while(n>k+2){
		int tt=0;
		for(int i=1;i<n;++i)if(test(i,n))pp[++tt]=i;
		if(tt%2){
			vector<int>vc(k);vc[k-1]=n;
			int t0=0;
			for(int i=1;i<=n-1;++i)if(test(i,n)){
				if(t0<k-1)vc[t0++]=i;
			}
			for(int i=1;i<=n-1;++i)if(!test(i,n)){
				if(t0<k-1)vc[t0++]=i;
			}
			invert(vc);
			bitset<505>bs;
			for(auto cu:vc)bs.set(cu);
			for(auto cu:vc){
				bs.reset(cu);mp[cu]^=bs;
			}
			tt=0;for(int i=1;i<n;++i)if(test(i,n))pp[++tt]=i;
		}
		for(int i=1;i<=tt;i+=2){
			int u=pp[i],v=pp[i+1],t1=0,t2=0;
			vector<int>v1(k),v2(k);
			v1[k-1]=v2[k-1]=n;v1[t1++]=u,v2[t2++]=v;
			bitset<505>bs;
			for(int j=1;j<=n-1&&t1<k-1;++j)if(j!=u&&j!=v){
				v1[t1++]=v2[t2++]=j,bs.set(j);
			}
			invert(v1),invert(v2);
			mp[u]^=bs,mp[v]^=bs;
		}
		--n;
	}
	int fl=0;
	if(k%2){
		--n,--k;fl=1;
	}
	for(int i=1;i<=n;++i)cc[i]=0;
	for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
		if(!test(i,j))continue;
		cz[i][j]=1;cc[i]^=1,cc[j]^=1;
	}
	int gs=0;
	for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
		if(cz[i][j]^cc[i]^cc[j])++gs;
	}
	if(gs%2){
		for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j)
			cz[i][j]=cz[i][j]^1;
	}
	for(int i=1;i<n;++i)for(int j=i+1;j<=n;++j){
		if(cz[i][j]^cc[i]^cc[j]){
			vector<int>vc(k+fl);
			if(fl)vc[k]=n+1;
			int t0=0;
			for(int l=1;l<=n;++l)if(l!=i&&l!=j)vc[t0++]=l;
			invert(vc);
		}
	}
}
//呜呜呜昨天默写歌词浪费了好多时间
//今天不能再重蹈覆辙了
