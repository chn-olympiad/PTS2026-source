#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll const maxn=5000;
ll const maxk=15000;
ll const mod=998244353;
ll C,T;
ll mi(ll a,ll k){
	ll res=1;
	while(k){
		if(k&1){
			res=res*a%mod;
		}
		a=a*a%mod;
		k>>=1;
	}
	return res;
}
ll n;
ll inv[maxk+1];
ll f[maxn+1][maxn+1];     //到点 i 时重链长度为 j 的概率 
ll p[maxn+1][maxn+1];     //点 i 所在重链长度为 j 的概率
ll g[maxn+1];             //点 i 连向 fa[i] 的边为重链的概率 
ll ff[maxn+1][2][maxn+1]; //踢掉某个点后,点 i 儿子重链长度之和为 j 的概率 
vector<ll>to[maxn+1];
ll fa[maxn+1];
ll siz[maxn+1];
ll dep[maxn+1];
void init(){
	for(ll i=1;i<=maxk;i++){
		inv[i]=mi(i,mod-2);
	}
}
void dfs(ll u){
	siz[u]=1;
	for(auto v:to[u]){
		if(v==fa[u]){
			continue;
		}
		fa[v]=u;
		dep[v]=dep[u]+1;
		dfs(v);
		siz[u]+=siz[v];
	}
	ll now=1;
	ll lst=0;
	for(auto av:to[u]){
		now=1;
		lst=0;
		for(ll i=0;i<=siz[u];i++){
			ff[u][now][i]=0;
		}
		ff[u][1][0]=1;
		for(auto v:to[u]){
			if(v==fa[u]||v==av){
				continue;
			}
			now^=1;
			lst^=1;
			for(ll i=0;i<=siz[u];i++){
				ff[u][now][i]=0;
			}
			for(ll i=siz[u];i>=0;i--){
				for(ll j=1;j<=i;j++){
					ff[u][now][i]+=ff[u][lst][i-j]*p[v][j]%mod;
					ff[u][now][i]%=mod;
				}
			}
		}
		for(ll i=0;i<=siz[u];i++){
			for(ll j=0;j<=siz[u];j++){
				p[u][i+1]+=ff[u][now][j]*p[av][i]%mod*(i*inv[i+j]%mod)%mod;
				p[u][i+1]%=mod;
				g[av]+=ff[u][now][j]*p[av][i]%mod*(i*inv[i+j]%mod)%mod;
				g[av]%=mod;
			}
		}
	}
	ll sum=0;
	for(ll i=0;i<=siz[u];i++){
		sum+=p[u][i];
		sum%=mod;
	}
	p[u][1]=(mod+1-sum)%mod;
}
void dfss(ll u){
	for(auto v:to[u]){
		if(v==fa[u]){
			continue;
		}
		for(ll i=1;i<=dep[u];i++){
			f[v][i]=f[u][i]*(1-g[v]+mod)%mod+f[u][i-1]*g[v]%mod;
			f[v][i]%=mod;
		}
		f[v][0]=f[u][0]*(1-g[v]+mod)%mod;
		dfss(v);
	}
}
void sol(){
	cin>>n;
	for(ll i=0;i<=n;i++){
		for(ll j=0;j<=n;j++){
			f[i][j]=0;
			p[i][j]=0; 
		}
		g[i]=0;
		to[i].clear();
		fa[i]=0;
		siz[i]=0;
		dep[i]=0;
	}
	for(ll i=1;i<n;i++){
		ll u,v;
		cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	dep[1]=1;
	dfs(1);
	f[1][0]=1;
	dfss(1);
	ll ans=0;
	for(ll i=1;i<=n;i++){
		ll sum=0;
		for(ll j=0;j<dep[i];j++){
			ans+=(dep[i]-j-1+mod)*f[i][j]%mod;
			ans%=mod;
			sum+=(dep[i]-j-1+mod)*f[i][j]%mod;
			sum%=mod;
		}
	}
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	init();
	cin>>C>>T;
	while(T--){
		sol();
	}
	
	
	return 0;
}
