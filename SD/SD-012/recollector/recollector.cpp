#include<bits/stdc++.h>
#define ll long long 
using namespace std;
const ll N=5010;
const ll mod=998244353;
ll c,t,n,cnt[N],sz[N],son[N];
ll f[N],dp[N],fa[N],ff[N];
vector<ll>vt[N];
void init(){
	for(ll i=0;i<=n+1;i++){
		vt[i].clear();
		cnt[i]=sz[i]=son[i]=0;
		f[i]=dp[i]=fa[i]=ff[i]=0;
	}
} 
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		b>>=1;a=a*a%mod;
	}
	return res%mod;
}
void dfs1(ll x,ll fath){
	fa[x]=fath;sz[x]=1;
	ll sum=0;
	for(ll i=0;i<vt[x].size();i++){
		ll v=vt[x][i];
		if(v==fath)continue;
	    dfs1(v,x);
		sz[x]+=sz[v];
		if(sz[v]>sz[son[x]])son[x]=v;
		sum+=cnt[v];
	}
	cnt[x]=cnt[son[x]]+1;
	for(ll i=0;i<vt[x].size();i++){
		ll v=vt[x][i];
		if(v==fath)continue;
		f[v]=cnt[v]*qpow(sum,mod-2)%mod;
		ff[v]=(sum-cnt[v])*qpow(sum,mod-2)%mod;
	}
}
void dfs2(ll x){
	if(x!=1){
		dp[x]=(f[x]*dp[fa[x]]%mod+ff[x]*(dp[fa[x]]+1)%mod)%mod;
	}
	for(ll i=0;i<vt[x].size();i++){
		ll v=vt[x][i];
		if(v==fa[x])continue;
		dfs2(v);
	}
}
void solve(){
	scanf("%lld",&n);
	init();
	for(ll i=1;i<n;i++){
		ll u,v;
		scanf("%lld%lld",&u,&v);
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	dfs1(1,0);
	dp[1]=0;
	dfs2(1);
	ll ans=0;
	for(ll i=1;i<=n;i++){
		ans=(ans+dp[i])%mod;
	}
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)solve();
	return 0;
}
