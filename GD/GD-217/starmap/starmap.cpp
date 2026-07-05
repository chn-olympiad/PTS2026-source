#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;
void init(int c, int t) {
    return;
}
int fa[N],vis[N],mxn;
int find(int x) {
	if(x==fa[x]) return x;
	return fa[x]=find(fa[x]);
}
void del(int x) {
	for(int i=1;i<=mxn;i++) find(i);
	for(int i=1;i<=mxn;i++) if(fa[i]==x) fa[i]=i;
}
void merge(int x,int y) {
	int fx=find(x),fy=find(y);
	if(fx==fy) del(fx);
	else fa[fx]=fy;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int res=0;
    if(k==2) {
    	report(n);
    	return ;
	}
    mxn=n;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=m;i++) merge(u[i],v[i]);
    for(int i=1;i<=n;i++) find(i);
    for(int i=1;i<=n;i++) vis[i]=0;
    for(int i=1;i<=n;i++) if(!vis[fa[i]]) vis[fa[i]]=1,res++;
    if(n%2==0) report(res+n*(n-2)/2);
    else report(n*(n-1)/2-res);
}
