#include<bits/stdc++.h>
using namespace std;
using ll=long long;using ull=unsigned long long;using uint=unsigned int;

constexpr int N=5e3+9,R=998244353;
int n,pa[N];
vector<int> adj[N];
ll sum[N],fsum[N],dp[N][N],hce[N]; //sum, sum of filial, dp, heacy chain expectation

ll qpow(ll x,ll y){
	ll res=1;
	for(;y;y>>=1,x=x*x%R) if(y&1) res=res*x%R;
	return res;
}

ll inv(ll x){
	x%=R;
	return qpow(x,R-2);
}

void dfs(int u){
	if(adj[u].size()==1&&u!=1){
		dp[u][1]=1;
		fsum[u]=0;
		sum[u]=1; //expected sum of this node's heavy chain length
		hce[u]=0;
		return;
	}
	for(auto& at:adj[u]){
		if(at==pa[u]) continue;
		pa[at]=u;
		dfs(at);
		fsum[u]=(fsum[u]+sum[at])%R;
	}
	for(auto& at:adj[u]){ //pull all the dp up
		if(at==pa[u]) continue;
//		cout<<u<<' '<<at<<' '<<dfsum<<'\n';
		for(int i=1;i<N;i++){
			if(!dp[at][i]) continue;
//			if(u==1&&at==3&&i==2) cout<<'@'<<(fsum[u]-sum[at]+i)*2%R<<'\n';
			dp[u][i+1]=(dp[u][i+1]+dp[at][i]*i%R*inv(fsum[u]-sum[at]+i+R)%R)%R; //itself becoming the heacy chain, adding the expectation to the respective length
			hce[at]=(hce[at]+dp[at][i]*i%R*inv(fsum[u]-sum[at]+i+R)%R)%R; //which is also the case
		}
	}
	for(int i=1;i<N;i++){
		if(!dp[u][i]) continue;
		sum[u]=(sum[u]+dp[u][i]*i)%R; //calculate self sum
	}
	
}

ll calc(int u){
	ll res=0;
	for(;pa[u];u=pa[u]) res=(res+1-hce[u]+R)%R;
	return res;
}

void solve(){
	cin>>n;
	for(auto& at:adj) at.clear();
	memset(dp,0,sizeof(dp));
	memset(pa,0,sizeof(pa));
	memset(fsum,0,sizeof(fsum));
	memset(sum,0,sizeof(sum));
	memset(hce,0,sizeof(hce));
	for(int i=1,u,v;i<=n-1;i++){
		cin>>u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	dfs(1);
//	for(int i=1;i<=8;i++) cout<<sum[i]*10%R<<' ';
//	cout<<'\n';
	ll ans=0;
	for(int i=2;i<=n;i++) ans=(ans+calc(i))%R;
	cout<<ans<<'\n';
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
//	cout<<10*inv(33)%R<<'\n';
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}

/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
