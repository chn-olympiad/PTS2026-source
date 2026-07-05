#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int flag;
void init(int c, int t){
	if(5<=c&&c<=7){
		flag=3;
	} 
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(flag==3){
		bool vis[N][N]={0};
		int ans=m;
		vector<vector<int> >q;
		for(int i=0;i<m;i++){
			vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
		}
		for(int i=1;i<=n;i++){
			while(1){
				int x=0,y=0;
				for(int j=1;j<=n;j++){
					if(j==i){
						continue;
					}
					if(!vis[i][j]){
						if(!x){
							x=j;
						}
						else{
							y=j;
							break;
						}
					}
				}
				if(x&&y){
					q.push_back({i,x,y});
					vis[i][x]=vis[x][i]=1;
					vis[i][y]=vis[y][i]=1;
					ans+=2;
					if(!vis[x][y]){
						vis[x][y]=vis[y][x]=1;
						ans++;
					}
					else{
						vis[x][y]=vis[y][x]=0;
						ans--;
					}
				}
				else{
					break;
				}
			}
		}
		report(ans);
		for(int i=0;i<q.size();i++){
			invert(q[i]);
		}
	}
}