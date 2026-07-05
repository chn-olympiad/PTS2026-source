#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

int cid;
void init(int c,int y){
	cid=c;
}

const int MAXN=505;
int deg[MAXN];

bool vis[MAXN][MAXN];
void update(vector<int> s){
	invert(s);
	for(auto x:s)
		for(auto y:s)
			if(x!=y) vis[x][y]^=1;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(cid==5||cid==6||cid==7){
		memset(deg,0,sizeof(deg));
		memset(vis,0,sizeof(vis));
		for(int i=0;i<m;i++){
			deg[u[i]]++;
			deg[v[i]]++;
			vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
		}
		
		int ans=0;
		for(int i=1;i<=n;i++){
			while(deg[i]+2<n) deg[i]+=2;
			ans+=deg[i];
		}
		ans>>=1;

		report(ans);
		for(int i=1;i<=n;i++){
			vector<int> e;
			for(int j=1;j<=n;j++)
				if(!vis[i][j]&&i!=j) e.push_back(j);
			for(int j=0;j+1<e.size();j+=2)
				update(vector<int>{i,e[j],e[j+1]});
		}
	}
	else{

	}
}