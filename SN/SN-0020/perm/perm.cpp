#include <bits/stdc++.h>
#include "perm.h"
int c, t, m = 0,n;
std::vector<int> jl;
std::vector<int> q;
int a[15][15];
int s[15];
int zflag=0;
int tj(int i,int j,int n){
	for(int i=0;i<n;i++){
		s[i]=0;
	}
	for(int i=0;i<n;i++){
		s[jl[i]]=1;
	}
	for(int i=0;i<n;i++){
		if(s[i]==0){
			return i;
		}
	}
	return n;
}
void dfs(int x,int zt,int n){
//	std::cerr<<x<<" "<<zt<<'\n';
	if(zflag==1){
		return ;
	}
	if(zt==(1<<n)-1){
		int flag=1;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				if(tj(i,j,n)!=a[i][j]){
					flag=0;
				}
			}
		}
		if(flag==1){
			for(int i=0;i<n;i++){
				q.push_back(jl[i]);
			}
			zflag=1;
		}
//		std::cerr<<"hl:"<<'\n';
		return ;
	}
	for(int i=1;i<=n;i++){
		if((zt&(1<<(i-1)))==0){
			jl.push_back(i-1);
			dfs(x+1,zt|(1<<(i-1)),n);
			jl.pop_back();
		}
	}
}
void init(int c,int t);
int query(int l,int r);
std::vector<int> perm(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			a[i][j]=query(i,j);
		}
	}
	dfs(0,0,n);
	return q;
}

