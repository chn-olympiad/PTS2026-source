#include<bits/stdc++.h>
#include "starmap.h"
#define umap unordered_map
#define mset multiset
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes\n"
#define no cout<<"No\n"
#define fi first
#define se second
#define all(x) (x).begin(),(x).end()
#define tmax(x,y) (x)=max(x,y)
#define tmin(x,y) (x)=min(x,y)
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=5e2+5,Inf=1e9+7;
int ty,n,m,k,p,e[N][N];
vi ndu,ndv;

namespace sub1{
	int ans[N][N];
	void solve(){
		memset(ans,0,sizeof ans);
		memset(e,0,sizeof e);
		for(int i=0,u,v;i<ndu.size();i++){
			u=ndu[i],v=ndv[i];
			if(u>v) swap(u,v);
			e[u][v]=1;
		}
		for(int u=2;u<=n;u++){
			for(int v=u+1;v<=n;v++){
				if(!e[u][v]){
					ans[u][v]=1;
					e[1][u]^=1,e[1][v]^=1;
					e[u][v]=1;
				}
			}
		}
		vi nd;
		for(int i=2;i<=n;i++){
			if(!e[1][i]){
				nd.pb(i);
			}
		}
		for(int i=0,u,v;i+1<nd.size();i+=2){
			u=nd[i],v=nd[i+1];
			ans[u][v]^=1;
			e[1][u]=e[1][v]=1;
			e[u][v]=0;
		}
		int res=0;
		for(int u=1;u<=n;u++){
			for(int v=u+1;v<=n;v++){
				res+=e[u][v];
			}
		}
		report(res);
		for(int u=1;u<=n;u++){
			for(int v=u+1;v<=n;v++){
				if(ans[u][v]){
					vi t={1,u,v};
					invert(t);
				}
			}
		}
	}
}
namespace sub2{
	vi num,res;
	int ma;
	void dfs(int i,int be){
		if(i==k+1){
			int cnt0=0,cnt1=0;
			for(int a=0;a<num.size();a++){
				for(int b=a+1,u,v;b<num.size();b++){
					u=num[a],v=num[b];
					if(e[u][v]){
						cnt1++;
					}else{
						cnt0++;
					}
				}
			}
			if(cnt0>cnt1&&cnt0-cnt1>ma){
				ma=cnt0-cnt1,res=num;
			}
			return;
		}
		for(int j=be;j<=n-(k-i);j++){
			num.pb(j);
			dfs(i+1,j+1);
			num.pop_back();
		}
	}
	void solve(){
		memset(e,0,sizeof e);
		for(int i=0,u,v;i<ndu.size();i++){
			u=ndu[i],v=ndv[i];
			if(u>v) swap(u,v);
			e[u][v]=1;
		}
		vector<vi>op;
		for(int i=1;i<=p;i++){
			ma=-Inf;
			dfs(1,1);
			if(ma==-Inf){
				break;
			}
			op.pb(res);
			for(int a=0;a<res.size();a++){
				for(int b=a+1,u,v;b<res.size();b++){
					u=res[a],v=res[b];
					e[u][v]^=1;
				}
			}
		}
		int res=0;
		for(int u=1;u<=n;u++){
			for(int v=u+1;v<=n;v++){
				res+=e[u][v];
			}
		}
		report(res);
		for(auto tmp:op){
			invert(tmp);
		}
	}
}

void init(int c,int t){
	ty=c;
}
void starmap(int aa,int bb,int cc,int dd,vi ee,vi ff){
	n=aa,m=bb,k=cc,p=dd;
	ndu=ee,ndv=ff;
	if(k==3){
		sub1::solve();
	}else{
		sub2::solve();
	}
}
/*

*/

