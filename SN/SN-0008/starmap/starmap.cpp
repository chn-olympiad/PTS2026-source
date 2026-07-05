#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
const int N=510;
int a[N][N],n,m,k,p;
void starmap(int nn, int mm, int kk, int pp, std::vector<int> u,std::vector<int> v) {
    n=nn,m=mm,k=kk,p=pp;
	for(int i=1;i<=n;i++)
	for(int j=1;j<=n;j++)a[i][j]=0;
	for(int i=0;i<(int)u.size();i++){
		int x=u[i],y=v[i];
		if(x>y)std::swap(x,y);
		a[x][y]=1;
	}
	report(n*(n-1)/2);
	for(int i=1;i<=n;i++)
	for(int j=i+1;j<=n;j++)
	if(!a[i][j])invert(std::vector<int>{i,j});
	return ;
}

