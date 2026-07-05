#include<bits/stdc++.h>
#include "starmap.h"
void init(int c, int t) {
    return;
}
int n,K,P,ans_ceng,ANS;
int ans[510][100];
int E[100][100];
int a[510][100];
void check(int top){
	for(int i=1;i<=top;i++){
		for(int l=1;l<=K;l++){
			for(int r=l+1;r<=K;r++){
				int x=a[i][l],y=a[i][r];
				E[x][y]^=1;E[y][x]^=1;
			}
		}
	}
	int sum=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(E[i][j])sum++;
		}
	}
	if(sum>ANS){
		ANS=sum;
		ans_ceng=top;
		for(int i=1;i<=top;i++){
			for(int j=1;j<=K;j++){
				ans[i][j]=a[i][j];
			}
		}
	}
	for(int i=1;i<=top;i++){
		for(int l=1;l<=K;l++){
			for(int r=l+1;r<=K;r++){
				int x=a[i][l],y=a[i][r];
				E[x][y]^=1;E[y][x]^=1;
			}
		}
	}
	return;
}
void dfs(int cnt,int sum,int ceng,int top){
	if(sum==K){
		dfs(1,0,ceng+1,top);
		return;
	}
	if(ceng==top+1){
		check(top);
		return;
	}
	if(cnt==n+1)return;
	a[ceng][sum+1]=cnt;
	dfs(cnt+1,sum+1,ceng,top);
	dfs(cnt+1,sum,ceng,top);
}
void starmap(int nn, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    n=nn;
    K=k;
    P=p;
    for(int i=0;i<m;i++){
    	E[u[i]][v[i]]=1;
    	E[v[i]][u[i]]=1;
	}
    for(int i=1;i<=P;i++){
    	dfs(1,0,1,i);
	}
    report(ANS);
    for(int i=1;i<=ans_ceng;i++){
    	std::vector<int>vt;
    	for(int j=1;j<=K;j++){
    		vt.push_back(ans[i][j]);
		}
		invert(vt);
	}
}
