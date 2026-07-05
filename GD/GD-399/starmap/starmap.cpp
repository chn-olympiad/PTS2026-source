#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=500+5,MAXM=2e5+5,inf=1e9+5;
bool vis[MAXN][MAXN];
std::vector<int> t;
int anst;
std::vector<int> ans[MAXM];
void init(int c,int t){
	return;
}
void dfs(int d,int now,int n,int k,int num){
	if(d==k){
		int sum=0;
		for(int i=0;i<k;i++){
			for(int j=i+1;j<k;j++){
				sum+=vis[t[i]][t[j]];
			}
		}
		if(sum<anst){
			anst=sum;
			for(int i=0;i<k;i++){
				ans[num][i]=t[i];
			}
		}
		return;
	}
	for(int i=now+1;i<=n;i++){
		t[d]=i;
		dfs(d+1,i,n,k,num);
	}
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	memset(vis,false,sizeof(vis));
	for(int i=0;i<m;i++){
		vis[u[i]][v[i]]=vis[v[i]][u[i]]=true;
	}
	for(int i=0;i<=p;i++){
		ans[i].clear();
		for(int j=1;j<=k;j++){
			ans[i].push_back(0);
		}
	}
	int sum=0,num=0;
	while(true){
		anst=inf;
		t.clear();
		for(int i=1;i<=k;i++){
			t.push_back(0);
		}
		dfs(0,0,n,k,num+1);
		if(anst>=(k*(k-1)/2+1)/2){
			break;
		}
		sum+=k*(k-1)/2-2*anst;
		num++;
		for(int i=0;i<k;i++){
			for(int j=i+1;j<k;j++){
				vis[ans[num][i]][ans[num][j]]^=1;
				vis[ans[num][j]][ans[num][i]]^=1;
			}
		}
	}
	report(m+sum);
	for(int i=1;i<=num;i++){
		invert(ans[i]);
	}
}
