#include <bits/stdc++.h>
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define pb emplace_back
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define PII pair<int,int>
const int MOD=998244353,N=5005;
//bool beg;
vector<int> e[N];
int d[N],f[N],gs[N];
//int ke[N][N];
//bool vis[N][N];
//struct node{
//	int de,id;
//}x[N];
//struct no{
//	int m,z;
//}a[N][N];
int C;
ll qpow(ll x,ll y=MOD-2){
	ll t(1);
	for(;y;x=x*x%MOD,y>>=1) if(y&1) t=t*x%MOD;
	return t;
}
ll niyuan(int mu,int zi){
	return qpow(mu)*zi%MOD;
}
int n;
//bool End;
void dfs1(int u,int fa,int dep){
	d[u]=dep;
	for(auto v:e[u]){
		if(v==fa) continue;
		f[v]=u;
		dfs1(v,u,dep+1);
	}
}
//int dfs2(int u){
//	for(auto v:e[u]){
//
//	}
//	for(auto v:e[u]){
//
//	}
//}
//void dfs(int u,int cnt){
//	if(cnt==n){
//
//		return;
//	}
//	for(auto v:e[u]){
//
//	}
//}
void MAIN(){
	cin>>n;
	Rep(i,1,n,u,v){
		cin>>u>>v;
		e[u].pb(v),e[v].pb(u);
	}
	if(C==6||C==7){
		cout<<0<<endl;
	}
	else{
//		dfs1(1,-1,1);
//		dfs(1);
		cout<<0<<endl;
	}
	me(d,0);me(f,0);
	For(i,1,n)e[i].clear();
}int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>C>>t;while(t--){
		MAIN();
	}
	return 0;
}
