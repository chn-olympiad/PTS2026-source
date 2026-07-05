#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=25;
void init(int c,int t){
    return;
}
int len,ans,ansi,num[N],g[N][N],b[N][N];
vector<int> coc;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(n>8){
		report(1ll*n*(n-1)/2); return;
	}
	len=ans=ansi=0;
    for(int i=1;i<=m;i++) g[u[i-1]][v[i-1]]=g[v[i-1]][u[i-1]]=1;
	for(int i=1;i<(1<<n);i++){
		if(__builtin_popcount(i)==p) num[len++]=i;
	}
	for(int i=0;i<(1<<len);i++){
		if(__builtin_popcount(i)>p) continue;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++) b[i][j]=0;
		}
		for(int j=0;j<len;j++){
			if(!(i>>j&1)) continue;
			for(int l=0;l<n;l++){
				if(!(num[j]>>l&1)) continue;
				for(int r=l+1;r<n;r++){
					if(num[j]>>r&1) b[l+1][r+1]^=1;
				}
			}
		}
		int sum=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(g[i][j]^b[i][j]) sum++;
			}
		}
		if(sum>ans) ans=sum,ansi=i;
	}
	report(ans);
	for(int i=0;i<len;i++){
		if(!(ansi>>i&1)) continue;
		coc.clear();
		for(int j=0;j<n;j++){
			if(num[i]>>j&1) coc.push_back(i+1);
		}
		invert(coc);
	}
}
