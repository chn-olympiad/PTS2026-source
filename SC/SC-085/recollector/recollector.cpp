#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=5e3+5,mod=998244353;
vector<ll>e[N];
ll n,T;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b=b/2;
	}
	return res;
}
ll l[N],fa[N];
void dfs1(ll u,ll fath){
	fa[u]=fath;
	int js=0;
	for(ll v:e[u]){
		if(v==fath)continue;
		dfs1(v,u);
		js++;
	}
	if(!js)l[u]=1;
	else{
		int sum=0;
		for(int v:e[u]){
			if(v==fath)continue;
			sum=(sum+l[v])%mod;
		}
		for(int v:e[u]){
			if(v==fath)continue;
			l[u]=(l[u]+l[v]*(l[v]+1)%mod*qpow(sum,mod-2)%mod)%mod;
		}
	}
}
void add(ll u,ll v){e[u].push_back(v);}
ll p[N],np[N];
ll ans=0;
void dfs2(ll u){
	while(fa[u]){
		ll fath=fa[u];
		ll sum=0;
		for(ll v:e[fath]){
			if(v==fa[fath])continue;
			sum=(sum+l[v])%mod;
		}
		for(int i=0;i<=n;i++)np[i]=0;
		for(ll i=1;i<=n;i++)np[i]=p[i-1]*(sum-l[u])%mod*qpow(sum,mod-2)%mod;
		for(ll i=0;i<=n;i++)p[i]=p[i]*l[u]%mod*qpow(sum,mod-2)%mod;
		for(ll i=0;i<=n;i++)p[i]=(p[i]+np[i])%mod;
		u=fa[u];
//		cout<<u<<' '<<fa[u]<<'\n';
	}
}
void work(ll x){
	memset(p,0,sizeof(p));
	p[0]=1;
	dfs2(x);
	cout<<x<<'\n';
	for(ll i=0;i<=n;i++)ans=(ans+p[i]*i%mod)%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T>>T;
	while(T--){
		cin>>n;
		for(ll i=1;i<=n;i++)e[i].clear();
		memset(l,0,sizeof(l));
		memset(fa,0,sizeof(fa));
		for(ll i=1;i<=n-1;i++){
			ll u,v;cin>>u>>v;
			add(u,v);add(v,u);
		}
		ans=0;
		dfs1(1,0);
		for(int i=1;i<=n;i++)work(i);
//		work(500);
		cout<<ans<<'\n';
	}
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