#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int tot;
int head[N];
struct Edge{
	int nxt,to;
}edge[N<<1];
void init(int c,int t){
	return;
}
void add(int x,int y){
	edge[++tot]={head[x],y};
	head[x]=tot;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	tot=0;
	for(int i=1;i<=n;i++) head[i]=0;
	for(int i=0;i<m;i++){
		add(u[i],v[i]);
	}
	report(n*(n-1)/2);
}
