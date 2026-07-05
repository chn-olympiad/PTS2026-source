#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long LL;
const LL N=505;
LL lim;
void init(int c, int t)
{
	lim=c;
}
bool e[N][N]; int deg[N];
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v)
{
	memset(e,0,sizeof(e));
	memset(deg,0,sizeof(deg));
	for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1,deg[u[i]]++,deg[v[i]]++;
	LL ans=0;
	for(int i=1;i<=n;i++) ans+=deg[i]%(k-1);
	report(n*(n-1)/2-ans);
}
