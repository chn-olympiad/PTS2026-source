#include<iostream>
#include<cstdio>
#include<vector>
#include "starmap.h"
using namespace std;
bool fl=true;
const int MAXN=1005;
int cnt[MAXN][MAXN];
vector<vector<int> >ans;
int n,k;
bool used[MAXN];
void dfs(int x,int y){
	if(x==k+1){
		int hav=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(used[i]&&used[j]){
					hav+=cnt[i][j];
				}
			}
		}
		if(hav<k*(k-1)/2-hav){
			vector<int>now;
			for(int i=1;i<=n;i++){
				if(used[i]){
					now.push_back(i);
				}
				for(int j=i+1;j<=n;j++){
					if(used[i]&&used[j]){
						cnt[i][j]^=1;
					}
				}
			}
			fl=false;
			ans.push_back(now);
		}
		return ;
	}
	if(y==n+1||n-y+x+1<=k)return ;
	for(int i=y;i<=n;i++){
		used[i]=true;
		dfs(x+1,i+1);
		used[i]=false;
	}
}
void init(int c,int t){
	
}
void starmap(int N, int m, int K, int p, std::vector<int> u,
std::vector<int> v){
	ans.clear();
	n=N;k=K;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)cnt[i][j]=0;
	}
	for(int i=0;i<m;i++){
		if(u[i]>v[i])swap(u[i],v[i]);
		cnt[u[i]][v[i]]++;
	}
	do{
		fl=true;
		dfs(1,1);
	}while(!fl);
	int hav=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			hav+=cnt[i][j];
		}
	}
	report(hav);
	for(int i=0;i<ans.size();i++){
		invert(ans[i]);
	}
}
