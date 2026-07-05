//两个非传统吗，警告两次立即执行。
//笑点：2h 怒战 T1 的得分已经比 Day1 总分高了。 
//喜报：会 0pts，浪费 20min 
#include <bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}
int mp[10][10],ans;
std::vector<int> ve;
std::vector<std::vector<int>> cao;
void dfs1(int x,int n,int now,int k){
	if(x>n){
		if(now==k){
			cao.push_back(ve);
		}
		return;
	}
	dfs1(x+1,n,now,k);
	if(now<k){
		ve.push_back(x);
		dfs1(x+1,n,now+1,k);
		ve.pop_back();
	}
}
std::vector<int> now,as;
void dfs2(int x,int n,int k,int p){
//	std::cerr<<cao.size()<<"\n";
	int cnt=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			cnt+=mp[i][j];
		}
	} 
	if(cnt>ans){
		as=now;
		ans=cnt;
	} 
	if(x>p){
		return;
	}
	for(int i=0;i<cao.size();i++){
		for(int j=0;j<cao[i].size();j++){
			for(int k=j;k<cao[i].size();k++){
				int x=cao[i][j],y=cao[i][k];
				mp[x][y]^=1;
				mp[y][x]^=1;
			}
		}
		now.push_back(i);
		dfs2(x+1,n,k,p);
		now.pop_back();
		for(int j=0;j<cao[i].size();j++){
			for(int k=j;k<cao[i].size();k++){
				int x=cao[i][j],y=cao[i][k];
				mp[x][y]^=1;
				mp[y][x]^=1;
			}
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	ans=0;
	for(int i=0;i<m;i++){
		mp[u[i]][v[i]]=1;
		mp[v[i]][u[i]]=1;
	}
	dfs1(1,n,0,k);
	dfs2(1,n,k,4);
	report(ans);
	for(auto x:as){
		invert(cao[x]);
	}
}
/*
0 1
8 5 4 20
1 2
2 3
1 8
8 5
7 6
*/
