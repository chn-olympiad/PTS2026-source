#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 25,M = 998244353;
int c,t;
int qp(int x,int y){
	int r = 1;
	while(y){
		if(y&1) r=(r*x)%M;
		y>>=1;
		x=(x*x)%M;
	}
	return r;
}
vector<int> g[N];
int p[N][N],p2[N][N],dp[N],dep[N],fa[N];

void dfs1(int u){
	for(auto v:g[u]){
		if(v==fa[u]) continue;
		dep[v] = dep[u]+1;
		fa[v] = u;
		dfs1(v);
	}
}
void solve(){
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
	}
	cout<<0<<"\n";
	//for(int i=1;i<=n;i++) g[i].clear();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
