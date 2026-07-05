#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define pb emplace_back
#define PII pair<int,int>

const int N=505;

ll mx=0;

bool cc[N][N],q[N][N];
bool vis[N],bk[N];
int s[N];

int doit(int cnt,ll sum,int k,int n){
	if(cnt==k+1){
		return sum;
	}
	Rep(i,0,n){
		if(vis[i]) continue;
		vis[i]=1;
		ll kk=doit(cnt+1,sum+1<<i,k,n);
		vis[i]=0;
		return kk;
	}
	return sum;
}

void dfs(int u,int cnt,int k,int p,int n){
	ll ct=0;
	For(i,1,n){
		For(j,i+1,n){
			if(cc[i][j])++ct;
		}
	}
	mx=max(mx,ct);
	if(cnt>p){
		return;
	}
	ll sum=doit(1,0,k,n);
	while(bk[sum]) sum=doit(1,0,k,n);
	bk[sum]=1;
	Rep(i,0,n){
		if(sum&(1<<i)==1) s[++s[0]]=i;
	}
	For(i,1,s[0]){
		For(j,i+1,s[0]){
			q[i][j]=cc[i][j];
			cc[i][j]=!cc[i][j];
		}
	}
	dfs(u+1,cnt+1,k,p,n);
	bk[sum]=0;
	For(i,1,s[0]){
		For(j,i+1,s[0]){
			cc[i][j]=q[i][j];
		}
	}
	me(s,0);
}

void init(int c, int t){
	return;
}

void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
	me(vis,0),me(bk,0),me(cc,0),me(q,0),me(s,0);
	Rep(i,0,m){
		cc[u[i]][v[i]]=cc[v[i]][u[i]]=1;
	}
	dfs(1,1,k,p,n);
	cout<<mx<<endl;
}