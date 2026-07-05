#include "starmap.h"
//#include "grader2.cpp"
#include <bits/stdc++.h>
using namespace std;
constexpr int N=510;
int n,m,K,up,dg[N],G[N][N];
void init(int op,int T){}
void starmap(int _n,int _m,int _K,int _up,vector<int> _u,vector<int> _v){
	n=_n,m=_m,K=_K,up=_up;
	memset(dg,0,sizeof dg);
	memset(G,0,sizeof G);
	for(int i=0;i<m;i++){
		dg[_u[i]]++,dg[_v[i]]++;
		G[_u[i]][_v[i]]=G[_v[i]][_u[i]]=1;
	}
	vector<vector<int>> ans;
	for(int i=1;i<=up;i++){
		for(int j=1;j<=n;j++){
			if(dg[j]<n-2){
				int u=0,v=0;
				for(int k=1;k<=n;k++){
					if(j!=k&&!G[j][k]){
						if(u){
							v=k;
							break;
						}
						u=k;
					}
				}
				ans.push_back({j,u,v});
				dg[u]++,dg[v]++,dg[j]+=2;
				G[j][u]=G[j][v]=G[u][j]=G[v][j]=1;
				if(G[u][v]){
					dg[u]--,dg[v]--;
					G[u][v]=G[v][u]=0;
				}
				else{
					dg[u]++,dg[v]++;
					G[u][v]=G[v][u]=1;
				}
				break;
			}
		}
	}
	int ans2=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			ans2+=G[i][j];
		}
	}
	report(ans2);
	for(auto i:ans){
		invert(i);
	}
}