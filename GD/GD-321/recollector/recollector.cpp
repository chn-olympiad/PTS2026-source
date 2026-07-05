#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5004;
const int MOD=998244353;
ll c,t,n,ans,f[N],dp[N],dep[N];
ll tot,head[N];
struct Edge{
	ll to,nxt;
}e[N<<1];
void add_edge(ll u,ll v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
ll quick_power(ll base,ll power){
	ll result=1;
	while(power>0){
		if(power&1){
			result*=base;
			result%=MOD;
		}
		power>>=1;
		base*=base;
		base%=MOD;
	}
	return result;
}
void dfs1(ll u,ll fa){
	dep[u]=1;
	ll sum=0;
	for(int i=head[u];i;i=e[i].nxt){
		ll v=e[i].to;
		if(v==fa){
			continue;
		}
		dfs1(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		sum+=dep[v];
	}
	for(int i=head[u];i;i=e[i].nxt){
		ll v=e[i].to;
		if(v==fa){
			continue;
		}
		f[v]=dep[v]*quick_power(sum,MOD-2)%MOD;
	}
}
void dfs2(ll u,ll fa){
	for(int i=head[u];i;i=e[i].nxt){
		ll v=e[i].to;
		if(v==fa){
			continue;
		}
		dp[v]=((dp[u]+1)*(1-f[v]+MOD)%MOD+dp[u]*f[v]%MOD)%MOD;
		dfs2(v,u);
	}
}
void init(){
	ans=tot=0;
	for(int i=1;i<=n;i++){
		head[i]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		init();
		for(int i=2;i<=n;i++){
			ll u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
		dfs1(1,0);
		dfs2(1,0);
		for(int i=2;i<=n;i++){
			ans=(ans+dp[i])%MOD;
		}
		cout<<ans<<'\n';
	}
	return 0;
}
