#include "starmap.h"
#include<bits/stdc++.h>
std::bitset<505>w[505];int i,j,I,J,z,s,t,x,y,a[200200];double T;std::mt19937 r;
void init(int c, int t){}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(i=n;i;)for(j=--i;j;w[--j][i]=0);
	for(s=t=m;m--;w[u[m]-1][v[m]-1]=1);
	for(T=30,x=z=0;z^p;T*=0.995,a[z++]=y,s<t?s=t,x=z:0)for(;;){
		for(;__builtin_popcount(y=r()&(1<<n)-1)^k;);
		for(I=y;I;I&=I-1)for(J=I&I-1,i=__builtin_ctz(I);J;J&=J-1)if(j=__builtin_ctz(J),w[i][j])--t,w[i][j]=0;else++t,w[i][j]=1;
		if(s>t&&r()>4294967295*exp((t-s)/T))for(I=y;I;I&=I-1)for(J=I&I-1,i=__builtin_ctz(I);J;J&=J-1)if(j=__builtin_ctz(J),w[i][j])--t,w[i][j]=0;else++t,w[i][j]=1;else break;
	}
	for(i=0,report(s);i^x;){std::vector<int>q;for(y=a[i++];y;y&=y-1)q.push_back(__builtin_ffs(y));invert(q);}
}
