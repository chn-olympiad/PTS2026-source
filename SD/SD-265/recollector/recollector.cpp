#include<bits/stdc++.h>
#define re register
#define rep(i,a,b) for(re int i=(a);i<=(b);i++)
typedef long long ll;
using namespace std;
const int N=5009;
ll c,t,n,u,v;
vector<ll> G[N];
vector<ll> ks[N];
ll dp[N];
ll dfs(ll u,ll fa){
	if(G[u].empty()){
		return 0;
	}
	for(int v = 0;v<G[u].size();v++){
		if(G[u][v]!=fa){
			dfs(G[u][v],u);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		rep(i,1,n) G[i].clear();
		cin>>n;
		bool ff=1;
		rep(i,1,n-1){
			cin>>u>>v;
			if(u!=i&&v!=i+1)ff=0;
			G[v].push_back(u);
			G[u].push_back(v);
		}
		if(ff){
			cout<<0<<endl;continue;
		} 
		dfs(1,0);
	}
	
	return 0;
} 
