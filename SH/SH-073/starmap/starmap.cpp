#include "starmap.h"
#include<bits/stdc++.h>
const int N=505;
int b[N][N];
std::vector<int> ans[N*N*4];
void init(int c, int t){
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			b[i][j]=0;
		}
	}
	for(int i=0;i<m;++i){
		b[u[i]][v[i]]=1;
		b[v[i]][u[i]]=1;
	}
	int cnt=0;
	for(int i=1;i<=n;++i){
		int x=0;
		for(int j=1;j<=n;++j)if(i!=j){
			if(b[i][j]==0){
				if(x>0){
					cnt++;
					ans[cnt].clear();
					ans[cnt].push_back(i);
					ans[cnt].push_back(j);
					ans[cnt].push_back(x);
					b[i][j]=b[j][i]=b[i][x]=b[x][i]=1;
					b[j][x]=1-b[j][x];
					b[x][j]=1-b[x][j];
					x=0;
				}
				else{
					x=j;
				}
			}
		}
	}
	int ret=0;
	for(int i=1;i<n;++i){
		for(int j=i+1;j<=n;++j){
			ret+=b[i][j];
		}
	}
    report(ret);
    for(int i=1;i<=cnt;++i){
		invert(ans[i]);
	}
}
