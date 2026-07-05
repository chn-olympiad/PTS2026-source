#include<bits/stdc++.h>
#include "perm.h"
int rem[30][30],id,a[30],b[30],vis;
std::vector<int> res;
bool st[30];

void init(int c, int t) {
	id=c;
    return;
}

bool check(int n){
	for(int i=0;i<vis;i++) b[i]=a[i]+1;
	b[vis]=0;
	for(int i=vis;i<=n-2;i++) b[i+1]=a[i]+1;
	
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			int s=0;
			for(int k=i;k<=j;k++){
				if(b[k]<rem[i][j]) s++;
				if(b[k]==rem[i][j]) return false;
			}
			if(s!=rem[i][j]) return false;
		}
	}
	
	return true;
}

bool dfs(int n,int u){
	if(u>=n-1){
		if(check(n)) return true;
		return false;
	}
	for(int i=0;i<=n-2;i++){
		if(st[i]) continue;
		st[i]=1;
		a[u]=i;
		if(dfs(n,u+1)) return true;
		st[i]=0;
	}
	return false;
}

void solve1(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			rem[i][j]=query(i,j);
			if(i==j&&rem[i][j]==1) vis=i; 
		}
	}
	memset(st,0,sizeof(st));
	dfs(n,0);
	
	for(int i=0;i<n;i++) res.push_back(b[i]);
}

std::vector<int> perm(int n) {
	res.clear();
	
	solve1(n);
	
    return res;
}
