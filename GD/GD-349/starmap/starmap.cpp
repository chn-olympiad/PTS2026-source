#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int test_id;
void init(int c,int t){ test_id=c; return; }
const int N=5e2+10;
bool vis[N][N];
vector<vector<int>>ans;
int lk,cnt,up,a[N],qk,qp,qn,qlm;
void dfs(int stp,int lmt){
	if(stp>qk){
		if(cnt>=qp) return;
		if(lmt!=0) return;
		int cot=0,prec=0;
		for(int i=1;i<=qk;i++) for(int j=i+1;j<=qk;j++)
			cot++,prec+=vis[a[i]][a[j]];
		cot-=2*prec;
		if(cot<=0){ return;  }
		for(int i=1;i<=qk;i++) for(int j=i+1;j<=qk;j++)
			vis[a[i]][a[j]]^=1, vis[a[j]][a[i]]^=1;
		up=1; ++cnt; lk+=cot;
		vector<int>cho(qk);
		for(int i=1;i<=qk;i++)
			cho[i-1]=a[i];
		ans.push_back(cho);
		return;
	}
	for(int i=a[stp-1]+1;i<=qn;i++){
		int cw=0;
		for(int j=1;j<stp;j++)
			cw+=vis[i][a[j]];
		a[stp]=i;
		dfs(stp+1,lmt-cw); 
		a[stp]=0;
	}
	return;
}
void starmap(int n,int m,int ck,int p,vector<int>u,vector<int>v){
	qk=ck; qp=p; qn=n;
	memset(vis,0,sizeof(vis));
	for(int i=0;i<m;i++){	
		vis[u[i]][v[i]]=1;
		vis[v[i]][u[i]]=1;
	}
	if(n<=18){
		ans.clear();
		lk=m,cnt=0;
		while(cnt<p){
			up=0;
			for(int i=0;i<p;i++){
				qlm=i;
				dfs(1,i);
			}
			if(!up) break;
		} 
		report(lk);
		for(auto v:ans) invert(v);
		return;
	}
	if(ck==3){
		ans.clear();
		lk=m; cnt=0; 
		while(cnt<p){
			up=0;
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)for(int k=j+1;k<=n;k++)
				if((vis[i][j]+vis[j][k]+vis[k][i])==0){
					if(cnt>=p) break;
					up=1;
					ans.push_back({i,j,k});
					vis[i][j]=vis[j][i]=1;
					vis[j][k]=vis[k][j]=1;
					vis[k][i]=vis[i][k]=1;
					lk+=3; ++cnt;
				}
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)for(int k=j+1;k<=n;k++)
				if((vis[i][j]+vis[j][k]+vis[k][i])==1){
					if(cnt>=p) break;
					up=1;
					ans.push_back({i,j,k});
					vis[i][j]^=1,vis[j][i]^=1;
					vis[j][k]^=1,vis[k][j]^=1;
					vis[k][i]^=1,vis[i][k]^=1;
					lk+=2-1; ++cnt;
				}		
			if(!up) break;
		}
		report(lk);
		for(auto v:ans) invert(v);
		return;
	}
	return;
} 
