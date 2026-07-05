#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
const int N=503;
int n,k,a[N][N];
void init(int c,int t){
	return;
}
int Calc(set<int> s){ int ret=0;
	for(int i:s) for(int j:s){
		if(i^j) ret+=a[i][j];
	}
	return ret;
}
void Change(set<int> s){
	for(int i:s) for(int j:s){
		if(i^j){
			a[i][j]^=1;
			a[j][i]^=1;
		}
	}
}
void dfs(int x,set<int> s){
	if(x==n+1){
		if(s.size()==k){ cout<<Calc(s)<<'\n';
			if(Calc(s)*2<k*(k-1)/2) Change(s);
		}
		return;
	}
	dfs(x+1,s);
	s.insert(x);
	dfs(x+1,s);
	s.erase(x);
}
void starmap(int nn,int m,int kk,int p,vector<int> u,vector<int> v){ n=nn; k=kk;
    rep(i,1,n) rep(j,1,n) a[i][j]=0;
	rep(i,0,m-1){
		a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	}
	set<int> s; s.clear();
	dfs(1,s);
	int ans=0;
	rep(i,1,n){
		rep(j,i+1,n) ans+=a[i][j];
	}
	report(ans);
}
