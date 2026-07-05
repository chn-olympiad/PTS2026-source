#include "perm.h"
#include<bits/stdc++.h>
std::bitset<30303>v;int i,j,x,y,z;std::pair<int,int>e[30303];
void init(int c, int t){}
std::vector<int> perm(int n){
	std::vector<int> q;
	for(i=y=n;i;q.push_back(v[--i]=0));
	for(i=z=0;++i^n;y=x)if(x=query(i,n-1))if(x^y)v[q[i-1]=x]=1;
	else e[z++]={x,i-1};else break;
	for(--i,y=n,j=n-1;j^i;y=x)if(x=query(0,--j),x^y)v[q[j+1]=x]=1;
	else e[z++]={x,j+1};
	for(i=0,j=1,std::sort(e,e+z);i^z;q[e[i++].second]=j++)for(;v[j];++j);return q;
}
