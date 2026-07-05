#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

const int N=501,M=250010;

int nn,kk;
bitset<N> e[N],tmp,U;
vector<int> ans[M];
int ccc;

void init(int c, int t) {
    return;
}
char cur[N];
int a[N][N];
void dfs(int u){
	if(cur[u]) return;
	cur[u]=1;
	tmp=e[u]^U;
	int cnt=0,p=tmp._Find_first();
	while(p<=nn) a[u][++cnt]=p,p=tmp._Find_next(p);
	int lst=ccc;
	for(int i=kk-1;i<=cnt;i+=kk-1){
		ans[++ccc].clear();
		ans[ccc].emplace_back(u);
//		printf("%d ",u);
		for(int j=i-kk+2;j<=i;++j) ans[ccc].emplace_back(a[u][j]);//,printf("%d ",a[u][j]);
//		puts("");
		tmp^=tmp;
		for(int j=0;j<kk;++j) tmp[ans[ccc][j]]=1;
		for(int j=0;j<kk;++j) e[ans[ccc][j]]^=tmp,e[ans[ccc][j]][ans[ccc][j]]=1;
	}
	int now=ccc;
	cur[u]=0;
	for(int j=lst+1;j<=now;++j)
		for(int k=0;k<kk;++k)
			dfs(ans[j][k]);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    nn=n;kk=k;
    for(int i=1;i<=n;++i) e[i]^=e[i],U[i]=1,e[i][i]=1;
    for(int i=0;i<m;++i){
//    	if(u[i]>v[i]) swap(u[i],v[i]);
    	e[u[i]][v[i]]=1;
    	e[v[i]][u[i]]=1;
	}
	ccc=0;
	for(int u=1;u<=n;++u) dfs(u);
	int res=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)
			if(e[i][j])
				++res;
//	printf("%d\n",res);
	report(res);
	for(int i=1;i<=ccc;++i) invert(ans[i]);
}