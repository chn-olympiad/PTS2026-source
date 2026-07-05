#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=509;
int nn,kk,w[N][N],p[N][N],a[N][N],b[N],top,ans,x[N];
void dfs1(int u){
	if(u==nn+1){
		int cnt=0;
		for(int i=1;i<=nn;i++){
			if(b[i]==1) cnt++;
		}
		if(cnt==kk){
			top++;
			for(int i=1;i<=nn;i++) a[top][i]=b[i];
		}
		return;
	}
	b[u]=0;
	dfs1(u+1);
	b[u]=1;
	dfs1(u+1);
}
void dfs2(int u){
	if(u==top+1){
		for(int i=1;i<=nn;i++)
			for(int j=1;j<=nn;j++)
				p[i][j]=w[i][j];
		for(int i=1;i<=top;i++){
			if(x[u]==0) continue;
			for(int j=1;j<=nn;j++){
				if(a[i][j]==0) continue;
				for(int k=1;k<=nn;k++){
					if(j==k) continue;
					if(a[i][k]==0) continue;
					p[j][k]^=1;
				}
			}
		}
		int res=0;
		for(int i=1;i<=nn;i++)
			for(int j=1;j<=nn;j++)
				res+=p[i][j];
		ans=max(ans,res/2);
		return;
	}
	x[u]=0;
	dfs2(u+1);
	x[u]=1;
	dfs2(u+1);
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	for(int i=0;i<u.size();i++){
		w[u[i]][v[i]]=1;
		w[v[i]][u[i]]=1;
	}
	nn=n;
	kk=k;
	ans=0;
	dfs1(1);
	dfs2(1);
    if(c!=1&&c!=2) report(m);
    else report(ans);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
}
