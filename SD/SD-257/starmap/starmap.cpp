#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=5e2+10;
int g[N][N],tot;
vector<int>s[N*N];
void init(int c,int t){
//	freopen("starmap.out","w",stdout);
	return;
}
void starmap(int n,int m,int K,int p,vector<int> u,vector<int> v){
	for(int i=0;i<m;i++)
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	int res=m;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!g[i][j]&&!g[i][k]&&!g[j][k]){
					res+=3;
					g[i][j]=g[i][k]=g[j][k]=1;
					s[++tot].push_back(i);
					s[tot].push_back(j);
					s[tot].push_back(k);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(g[i][j]+g[i][k]+g[j][k]==1){
					res++;
					if(g[i][j]){
						g[i][j]=0;
						g[i][k]=g[j][k]=1;
					}
					else if(g[i][k]){
						g[i][k]=0;
						g[i][j]=g[j][k]=1;
					}
					else{
						g[j][k]=0;
						g[i][j]=g[i][k]=1;
					}
					s[++tot].push_back(i);
					s[tot].push_back(j);
					s[tot].push_back(k);
				}
			}
		}
	}
	report(res);
	for(int i=1;i<=tot;i++)invert(s[i]);
}
/*
0 1
6 1 3 20
1 2
*/
