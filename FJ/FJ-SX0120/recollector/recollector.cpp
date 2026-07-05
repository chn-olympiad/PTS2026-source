/*
#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
using ll=long long;
ll qpow(ll x,ll y=mod-2){
	ll r=1; x%=mod;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod,y>>=1;
	}
	return r;
}
int n;
void test0(){
	cin>>n;
	vector<vector<int>> g(n+1);
	vector<vector<ll>> dp(n+1,vector<ll>(n+1));
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	
	function<void(int,int)>
	dfs1=[&](int u,int fa){
		bool is_leave=true;
		for(int v:g[u]){
			if(v==fa) continue;
			is_leave=false;
			dfs1(v,u);
			for(int c=1;c<=n;c++){
				dp[u][c]+=(c-1)*dp[v][c-1]%mod;
				dp[u][c]%=mod;
			}
		}
		if(is_leave){
			dp[u][1]=1;
		}
	};
	
	dfs1(1,1);
	cout<<dp[1][3];
	
	//ll tot=0;
	//for(int i=1;i<=n;i++){
	//	tot+=ans[i];
	//	tot%=mod;
	//}
	//cout<<tot<<"\n";
	//cout<<ans[4]*6%mod;
	//cout<<dp[2]*qpow(sum[1])*3%mod;
	//cout<<dp[3]*2%mod<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	//freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t=1;
	cin>>c;
	cin>>t;
	while(t--){
		test0();
	}
	return 0;
}
*/
#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
using ll=long long;
ll qpow(ll x,ll y=mod-2){
	ll r=1; x%=mod;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod,y>>=1;
	}
	return r;
}
int n;
void test0(){
	cin>>n;
	vector<vector<int>> g(n+1);
	vector<ll> sum(n+1),dp(n+1),ans(n+1);
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	
	function<void(int,int)>
	dfs1=[&](int u,int fa){
		for(int v:g[u]){
			if(v==fa) continue;
			dfs1(v,u);
			sum[u]=(sum[u]+dp[v])%mod;
		}
		for(int v:g[u]){
			if(v==fa) continue;
			dp[u]+=dp[v]*qpow(sum[u])%mod*dp[v]%mod;
			dp[u]%=mod;
		}
		dp[u]=(dp[u]+1)%mod;
	};
	
	function<void(int,int)>
	dfs2=[&](int u,int fa){
		for(int v:g[u]){
			if(v==fa) continue;
			ans[v]+=ans[u];
			ans[v]+=mod+1-dp[v]%mod*qpow(sum[u])%mod;
			ans[v]%=mod;
			dfs2(v,u);
		}
	};
	
	dfs1(1,1);
	dfs2(1,1);
	
	ll tot=0;
	for(int i=1;i<=n;i++){
		tot+=ans[i];
		tot%=mod;
	}
	cout<<tot<<"\n";
	//cout<<ans[4]*6%mod;
	//cout<<dp[2]*qpow(sum[1])*3%mod;
	//cout<<dp[3]*2%mod<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t=1;
	cin>>c;
	cin>>t;
	while(t--){
		test0();
	}
	return 0;
}
// buShiGeMenZheWoZuoShaYa

/*
#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
using ll=long long;
ll fac[N*5],ifac[N*5];
ll qpow(ll x,ll y=mod-2){
	ll r=1; x%=mod;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod,y>>=1;
	}
	return r;
}
int n;
void test0(){
	cin>>n;
	vector<vector<int>> g(n+1);
	vector<ll> sum(n+1),sz(n+1,1);
	vector<vector<ll>> dp(n+1,vector<ll>(n+1));
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	//return;
	
	function<void(int,int)> dfs1=[&](int u,int fa){
		//cout<<u<<" "<<fa<<endl;
		ll prod=1;
		bool flag=false;
		for(int v:g[u]){
			if(v==fa) continue;
			flag=true;
			dfs1(v,u);
			prod=prod*sum[v]%mod;
			sz[u]+=sz[v];
		}
		for(int v:g[u]){
			if(v==fa) continue;
			for(int c=2;c<=n;c++){
				ll tmp=prod*qpow(sum[v])%mod;
				dp[u][c]+=(c-1)*dp[v][c-1]%mod*tmp%mod;
				dp[u][c]%=mod;
				sum[u]+=(c-1)*dp[v][c-1]%mod*tmp%mod;
				sum[u]%=mod;
			}
		}
		if(!flag){
			dp[u][1]=sum[u]=1;
		}
	};
	
	ll ans=0;
	function<void(int,int)> dfs2=[&](int u,int fa){
		
		for(int v:g[u]){
			if(v==fa) continue;
			
			ll prod=1;
			for(int v:g[u]){
				if(v==fa) continue;
				prod=prod*sum[v]%mod;
			}
			ll s=0;
			
			for(int c=2;c<=n;c++){
				ll tmp=prod*qpow(sum[v])%mod;
				s+=(c-1)*dp[v][c-1]%mod*tmp%mod;
				s%=mod;
			}
			
			
			ll p=(sum[u]+mod-s)%mod*qpow(sum[u])%mod;
			//cout<<u<<" "<<v<<" : "<<(sum[u]+mod-s)%mod<<"/"<<sum[u]<<" -> "<<sz[v]<<endl;
			//cout<<p*sz[v]*3%mod<<" dbg\n";
			//cout<<2*qpow(6)*3*3%mod<<" ddd\n";
			ans+=p*sz[v]%mod;
			ans%=mod;
			dfs2(v,u);
		}
	};
	
	dfs1(1,1);
	dfs2(1,1);
	//cout<<665496238*3LL%mod<<"\n";
	//cout<<ans*3LL%mod<<"\n";
	cout<<ans<<"\n";
	//return;
}
int main(){
	//cout<<665496238*3LL%mod; return 0;
	freopen("recollector1.in","r",stdin);
	//freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	fac[0]=ifac[0]=1;
	for(int i=1;i<=N*2;i++){
		fac[i]=fac[i-1]*i%mod;
		ifac[i]=qpow(fac[i]);
	}
	int c,t=1;
	cin>>c;
	cin>>t;
	while(t--){
		test0();
	}
	return 0;
}

*/
