#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> vt;
bool vis[100][100];
bool cho[100];
int ans1;
vector<int> ans2;
bool viss[100][100];
int nn;
void dfs(int d){
	if(d==vt.size()){
		for(int i=1;i<=nn;i++){
			for(int j=1;j<=nn;j++){
				viss[i][j]=vis[i][j];
			}
		}
		for(int i=0;i<vt.size();i++){
			if(!cho[i]) continue;
			int m=vt[i];
			for(int j=1;j<=nn;j++){
				if(!(m&(1<<(j-1)))) continue;
				for(int k=j+1;k<=nn;k++){
					if(!(m&(1<<(k-1)))) continue;
					viss[j][k]=!viss[j][k];
				}
			}
		}
		int cnt=0;
		for(int i=1;i<=nn;i++){
			for(int j=i+1;j<=nn;j++){
				cnt+=viss[i][j];
			}
		}
		if(cnt>ans1){
			ans1=cnt;
			ans2.clear();
			for(int i=0;i<vt.size();i++){
				if(cho[i]) ans2.push_back(vt[i]);
			}
		}
		return ;
	}
	cho[d]=1;
	dfs(d+1);
	cho[d]=0;
	dfs(d+1);
	cho[d]=0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    nn=n;
    vt.clear();
    memset(vis,false,sizeof(vis));
    for(int i=0;i<u.size();i++){
    	if(u[i]<v[i]) vis[u[i]][v[i]]=true;
    	else vis[v[i]][u[i]]=true;
	}
    for(int i=0;i<(1<<n);i++){
    	int d=i;
    	int cnt=0;
    	while(d){
			cnt+=(d%2);    		
    		d>>=1;
		}
		if(cnt==k){
			vt.push_back(i);
		}
	}
	ans1=0;
	dfs(0);
	report(ans1);
//	cout<<ans1<<'\n';
	for(int i=0;i<ans2.size();i++){
		int m=ans2[i];
		vector<int> aaa;
		for(int j=1;j<=n;j++){
			if(m&(1<<(j-1))) aaa.push_back(j);
		}
		invert(aaa);
//		for(int i=0;i<aaa.size();i++) cout<<aaa[i]<<' ';
//		cout<<'\n';
	}
}
