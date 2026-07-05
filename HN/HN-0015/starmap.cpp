#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
int C;
bool vis[505][505];
vector<vector<int> > ans;
void init(int c,int t){C=c;return;}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	if(C==5||C==6||C==7){
		memset(vis,false,sizeof vis);ans.clear();
		for(int i=0; i<m; i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=true;
		for(int i=2; i<=n; i++) for(int j=i+1; j<=n; j++){
			if(vis[i][j]==false){
				ans.push_back({1,i,j});
				vis[1][i]^=1,vis[i][1]^=1,vis[1][j]^=1,vis[j][1]^=1,vis[i][j]^=1,vis[j][i]^=1;
			}
		}
		int sum=0,lst=0;
		for(int i=2; i<=n; i++){
			if(vis[1][i]) continue;
			if(!lst) lst=i,sum++;
			else ans.push_back({1,lst,i}),lst=0;
		}
		// for(auto p:ans){
		// 	for(int x:p) cout<<x<<' ';
		// 	cout<<'\n';
		// }
		report(n*(n-1)/2-sum);
		for(auto p:ans) invert(p);
		return;
	}
}
