#include <bits/stdc++.h>
using namespace std;
using ll=long long;
template<typename T>
ll SZ(const T &a){
	return a.size();
}
constexpr ll N=5010;
constexpr ll mod=998244353;
ll n,mxd[N],sz[N],g[N][N],_g[N],W[N],f[N][N];
ll fac[N],ifac[N],inv[N];
vector<ll> T[N];
ll qpow(ll a,ll b=mod-2){
	ll ans=1;
	for(;b;b/=2,(a*=a)%=mod){
		if(b%2){
			(ans*=a)%=mod;
		}
	}
	return ans;
}
void dfs(ll u){
	mxd[u]=sz[u]=1;
	if(!SZ(T[u])){
		f[u][1]=1;
		return;
	}
	g[u][0]=1;
	ll s=0;
	for(ll v:T[u]){
		T[v].erase(find(T[v].begin(),T[v].end(),u));
		dfs(v);
		sz[u]+=sz[v];
		mxd[u]=max(mxd[u],mxd[v]+1);
		for(ll i=0;i<=s;i++){
			_g[i]=g[u][i];
			g[u][i]=0;
		}
		for(ll i=0;i<=s;i++){
			for(ll j=1;j<=mxd[v];j++){
				(g[u][i+j]+=_g[i]*f[v][j])%=mod;
			}
		}
		s+=mxd[v];
	}
	for(ll v:T[u]){
		for(ll j=0;j<=s;j++){
			_g[j]=g[u][j];
			g[u][j]=0;
		}
		ll p=0;
		for(ll j=1;j<=mxd[v];j++){
			if(f[v][j]){
				p=j;
				break;
			}
		}
		ll iv=qpow(f[v][p]);
		for(ll j=0;j<=s-mxd[v];j++){
			ll s2=_g[p+j];
			for(ll k=p+1;k<=min(mxd[v],p+j);k++){
				(s2-=g[u][p+j-k]*f[v][k])%=mod;
			}
			g[u][j]=s2*iv%mod;
			for(ll k=1;k<=mxd[v];k++){
				ll w=g[u][j]*f[v][k]%mod*inv[j+k]%mod*k%mod;
				(f[u][k+1]+=w)%=mod;
				(W[v]-=w)%=mod;
			}
		}
		for(ll j=0;j<=s;j++){
			g[u][j]=_g[j];
		}
	}
}
void solve(){
	cin>>n;
	fac[0]=1;
	for(ll i=1;i<=n;i++){
		fac[i]=fac[i-1]*i%mod;
	}
	ifac[n]=qpow(fac[n]);
	for(ll i=n-1;i>=0;i--){
		ifac[i]=ifac[i+1]*(i+1)%mod;
	}
	for(ll i=1;i<=n;i++){
		inv[i]=fac[i-1]*ifac[i]%mod;
	}
	memset(f,0,sizeof f);
	memset(g,0,sizeof g);
	for(ll i=1;i<=n;i++){
		W[i]=1;
		T[i].clear();
	}
	for(ll i=1,u,v;i<n;i++){
		cin>>u>>v;
		T[u].push_back(v);
		T[v].push_back(u);
	}
	dfs(1);
	ll ans=0;
	for(ll i=2;i<=n;i++){
		(ans+=W[i]*sz[i])%=mod;
	}
	cout<<(ans+mod)%mod<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll op,T;
	cin>>op>>T;
	while(T--){
		solve();
	}
	return 0;
}