#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
int tc,n,m,K;
namespace sub1{
	int deg[505],ans,lim[505];
	bool e[505][505];
	void work(int x,int y,int z){
		e[x][y]^=1,e[y][z]^=1,e[z][x]^=1,
		e[x][z]^=1,e[z][y]^=1,e[y][x]^=1,invert({x,y,z});
	}
	void solve(vector<int>u,vector<int>v){
		ans=0;
		for(int i=1;i<=n;i++){
			deg[i]=0,lim[i]=n-1;
			for(int j=1;j<=n;j++)
				e[i][j]=0;
		}
		for(int x:u)
			deg[x]++;
		for(int x:v)
			deg[x]++;
		for(int i=1;i<=n;i++)
			lim[i]=n-1-((n&1)^(deg[i]&1)^1);
		for(int i=1;i<=n;i++)
			ans+=lim[i];
		report(ans>>1);
		for(int i=0;i<m;i++)
			e[u[i]][v[i]]=e[v[i]][u[i]]=1;
		for(int i=1;i<=n;i++)
			for(int j=1,lst=0;j<=n;j++)
				if(i!=j&&!e[i][j]){
					if(lst)
						work(i,j,lst),lst=0;
					else
						lst=j;
				}
	}
}
void init(int c,int t){
	tc=c;
}
void starmap(int N,int M,int _k,int p,vector<int>u,vector<int>v){
	n=N,m=M,K=_k,sub1::solve(u,v);
}