#include<iostream>
#include<cstdio>
#include<vector>
#include "starmap.h"
using namespace std;
const int N=505,M=200005;
int c,T,n,m,s,jl,sq;
bool bj[N][N];
vector<int> a,b,t[M];
void init(int C,int tt){
	c=C,T=tt;
	return; 
}
int calc(){
	int res=0,cnt=sq;
	for(int i:b){
		for(int j:b){
			if(bj[i][j]) res++,cnt--;
		}
	}
	return ((res>=cnt)?res:-1);
}
void dfs(int x,int y,int n,int k){
	if(n-x+1+y<k) return;
	if(y>k){
		int gt=calc();
		if(gt>jl) jl=gt,a=b;
		return;
	}
	dfs(x+1,y,n,k);
	b[y]=x,dfs(x+1,y,n,k);
	return;
}
void opr(){
	for(int i:b){
		for(int j:b){
			bj[i][j]^=1,bj[j][i]^=1;
		}
	}
	return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=0;i<m;i++) bj[u[i]][v[i]]=bj[v[i]][u[i]]=1;
	sq=k*(k-1)>>1;
	a.clear(),b.clear(),jl=0;
	for(int i=0;i<k;i++) b.push_back(0);
	dfs(1,0,n,k);
	while(jl>0&&p>0) t[++s]=a,opr(),p--,a.clear(),jl=0,dfs(1,0,n,k);
	int ans=0;
	for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) ans+=(bj[i][j]);
	report(ans);
	for(int i=0;i<s;i++) invert(t[i]);
	return;
}
