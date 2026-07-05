//SN-0011 liuyuhe fengdong B1-40
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
	
}
int g[505][505],numa[1<<18],mx,st[300005];
int ppc(int x){
	return __builtin_popcount(x);
}
void check(int s,int n){
	numa[s]=0;
	for(int i=1;i<=n;i++) if(s&(1<<(i-1)))
		for(int j=i+1;j<=n;j++) if(s&(1<<(j-1)))
			numa[s]+=(g[i][j]?-1:1);
	if(numa[s]>numa[mx]) mx=s;
}
void dfs(int x,int s,int k,int n){
	if(ppc(s)==k) return check(s,n);
	if(x>n) return;
	dfs(x+1,s,k,n),dfs(x+1,s+(1<<(x-1)),k,n);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++) g[i][j]=0;
	for(int i=0;i<m;i++) 
		g[min(u[i],v[i])][max(u[i],v[i])]=1;
	for(int i=1;i<=p;i++){
		mx=0,dfs(1,0,k,n);
		if(!mx){
			report(m);
			vector<int>s;
			for(int j=1;j<i;j++){
				s.clear();
				for(int l=0;l<n;l++)
					if(st[j]&(1<<l)) s.push_back(l+1);
				invert(s);
			}
			return;
		}
		else{
			st[i]=mx;
			for(int l=1;l<=n;l++) if(mx&(1<<(l-1)))
				for(int j=l+1;j<=n;j++) if(mx&(1<<(j-1))) g[l][j]^=1;
			m+=numa[mx];
		}
	}
	report(m);
	vector<int>s;
	for(int j=1;j<=p;j++){
		s.clear();
		for(int l=0;l<n;l++)
			if(st[j]&(1<<l)) s.push_back(l+1);
		invert(s);
	}
}
