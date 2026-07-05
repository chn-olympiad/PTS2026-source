#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
//report(c) 最大路径数为 c
//invert(s(vector<int>)) 举行关于 s 的仪式（将被集合包含的边全部取反） 
int C,T;
int f[N][N];
int cnt,n,m,k,Ans;
vector<vector<int>> cz;
vector<int> now,ans;
void init(int c,int t){C=c,T=t;return;}
void myinvert(vector<int> s){//与invert功能相同 
	for(int i=0;i<k;i++){
		for(int j=i+1;j<k;j++){
			if(f[s[i]][s[j]]) f[s[i]][s[j]]=f[s[j]][s[i]]=0,cnt--;
			else f[s[i]][s[j]]=f[s[j]][s[i]]=1,cnt++;
		}
	}
}
void pre(int k){
	for(int i=0;i<(1<<n);i++){
		vector<int>q;
		for(int j=0;j<n;j++){
			if(i&(1<<j))q.push_back(j+1);
		}
		if((int)q.size()==k) cz.push_back(q);
	}
//	for(auto u:cz){
//		for(auto v:u){
//			cout<<v<<" ";
//		} cout<<'\n';
//	}
}
void give(int N,int K){n=N,k=K;}
void dfs(int x,int la){
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cerr<<f[i][j]<<" ";
//		}cerr<<'\n';
//	}
//	cerr<<x<<" ";
	if(Ans<cnt){
		Ans=cnt;ans=now;
	}
	if(x==0)return;
	for(int i=la;i<(int)cz.size();i++){
		now.push_back(i);
		myinvert(cz[i]);
		dfs(x-1,la+1);
		now.pop_back();
		myinvert(cz[i]);
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	cz.clear();now.clear(),ans.clear();
	memset(f,0,sizeof(f));Ans=cnt=0;
	give(n,k);p=min(p,n*(n-1)/2);
	pre(k);
	for(int i=0;i<m;i++) {
		f[u[i]][v[i]]=f[v[i]][u[i]]=1;cnt++;
	} dfs(p,0);
	report(Ans);
	for(auto v:ans){
//		cerr<<cz[v].size()<<" ";
		invert(cz[v]);
	}
}
