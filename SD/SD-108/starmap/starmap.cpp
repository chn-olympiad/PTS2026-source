#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 505;
bool edg[N][N];
void init(int c,int t){
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	memset(edg,0,sizeof(edg));
	for(int i=0;i<m;i++){
		edg[v[i]][u[i]] = true;
	}
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=1;j<i;j++){
				if(!edg[i][j]){
					invert({i,j});
				}
			}
		}
	}
}
