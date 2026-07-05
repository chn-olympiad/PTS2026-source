#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;

const int N=505,M=(1<<18)+5,inf=1e9+7;
int pos[N],e[N][N],E[N],poc[M],S,f[M],g[M],n,K;

void init(int ID,int T){
	if(ID<=4) for(int s=0;s<1<<18;s++) poc[s]=poc[s>>1]+(s&1);
	return ;
}

void solve(){
	for(int s=0;s<=S;s++) f[s]=-inf;
	f[0]=0;
	for(int i=0;i<n;i++){
		for(int s=0;s<=S;s++) g[s]=-inf;
		for(int s=0;s<=S;s++){
			if(poc[s]>K||f[s]<-inf/2) continue;
			g[s]=max(g[s],f[s]);
			if(!(s>>i&1)){
				int p=poc[E[i]&s],q=poc[s];
				g[s|1<<i]=max(g[s|1<<i],f[s]+q-p-p);
			}
		}
		for(int s=0;s<=S;s++) f[s]=g[s];
	}
}

void starmap(int n,int m,int K,int Q,vector<int>U,vector<int>V){
	::n=n;::K=K;
	if(K==3){
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) e[i][j]=0;
		for(int i=0;i<m;i++){
			int u=U[i],v=V[i];
			if(u>v) swap(u,v);
			e[u][v]=1;
		}
		vector<tuple<int,int,int> >ans;
		for(int i=1;i<=n;i++) pos[i]=0;
		for(int u=1;u<=n;u++)
			for(int v=u+1;v<=n;v++)
				if(e[u][v]==0){
					if(pos[u]==v&&pos[v]==u){
						pos[u]=0;pos[v]=0;
					}
					else if(pos[u]&&pos[v]){
						int l=pos[u],r=pos[v];
						ans.emplace_back(l,u,v);
						ans.emplace_back(l,v,r);
						pos[u]=0;pos[v]=0;
						pos[l]=r;pos[r]=l;
					}
					else if(pos[u]){
						int w=pos[u];
						ans.emplace_back(w,u,v);
						pos[w]=v;pos[v]=w;pos[u]=0;
					}
					else if(pos[v]){
						int w=pos[v];
						ans.emplace_back(u,v,w);
						pos[w]=u;pos[u]=w;pos[v]=0;
					}
					else{
						pos[u]=v;
						pos[v]=u;
					}
				}
		int sum=0;
		for(int i=1;i<=n;i++)
			if(pos[i]) sum++;
		sum>>=1;
		sum=n*(n-1)/2-sum;
		report(sum);
		for(auto o:ans){
			int x,y,z;tie(x,y,z)=o;
			invert(vector<int>({x,y,z}));
		}
	}
	else{
		for(int i=0;i<n;i++) E[i]=0;
		for(int i=0;i<m;i++){
			int u=U[i]-1,v=V[i]-1;
			E[u]|=1<<v;
			E[v]|=1<<u;
		}
		S=(1<<n)-1;
		vector<vector<int> >ans;
		while(ans.size()<Q){
			solve();
			int mx=0,id=0;
			for(int s=0;s<=S;s++)
				if(poc[s]==K&&f[s]>mx) mx=f[s],id=s;
			if(mx<=0) break;
			vector<int>tmp;
			for(int i=0;i<n;i++)
				if(id>>i&1) tmp.push_back(i+1);
			ans.push_back(tmp);
			for(int x:tmp) E[x-1]^=id^1<<x-1;
		}
		int sum=0;
		for(int i=0;i<n;i++) sum+=poc[E[i]];
		sum>>=1;
		report(sum);
		for(auto &o:ans) invert(o);
	}
}
