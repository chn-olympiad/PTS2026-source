#include "starmap.h"
#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
void init(int c,int t){
}
const int N=20;
bool G[N][N];
int cnt=0,way[505];
vector<int> A[50000];
void dfs(int a,int b,int n,int K,vector<int> d){
	if(a==n+1){
		A[++cnt]=d;
		return ;
	}
	if(K-b<=n-a)  dfs(a+1,b,n,K,d);
	if(b<K){
		d.pb(a);
		dfs(a+1,b+1,n,K,d);
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			G[i][j]=0;
	for(int i=0;i<u.size();i++){
		int U=u[i],V=v[i];
		G[U][V]=G[V][U]=1;
	}
	cnt=0;
	{vector<int> t;dfs(1,0,n,k,t);}
	auto calc=[&](int p){
		int cnt=0;
		for(int i=0;i<A[p].size()-1;i++)
			for(int j=i+1;j<A[p].size();j++)
				if(!G[A[p][i]][A[p][j]])  cnt++;
				else  cnt--;
		return cnt;
	};
	auto update=[&](int p){
		for(int i=0;i<A[p].size()-1;i++)
			for(int j=i+1;j<A[p].size();j++){
				int u=A[p][i],v=A[p][j];
				G[u][v]^=1,G[v][u]^=1;
			}
	};
	int ans=m,len;
	for(int i=1;i<=p;i++){
		int mx=-0x7fffffff,pos;
		for(int j=1;j<=cnt;j++){
			int v=calc(j);
			if(v>=mx)  mx=v,pos=j;
		}
		if(mx<=0)  break;
		way[i]=pos,ans+=mx,len=i;
		update(pos);
	}
	report(ans);
	for(int i=1;i<=len;i++)
		invert(A[way[i]]);
}
#undef ll
#undef ull
#undef pii
#undef pb
#undef fi
#undef se