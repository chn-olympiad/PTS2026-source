#include<bits/stdc++.h>
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
constexpr int N=5005,mod=998244353;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
int n,siz[N],h[N];vector<int> Gr[N];
ll ans,inv[N],f[N][N],g[N];
inline void init(int n){
	for(int i=1;i<=n;i++)
		inv[i]=qpow(i,mod-2);
}
void dfs1(int x,int fa){
	siz[x]=1,h[x]=1;
	for(const auto &y:Gr[x])
		if(y!=fa){
			dfs1(y,x);
			siz[x]+=siz[y];
			h[x]=max(h[x],h[y]+1);
		}
}
inline void mul(ll *f,ll *g,int n,int m){
	static ll h[N];
	for(int i=0;i<=n+m;i++)h[i]=0;
	for(int i=0;i<=n;i++)
		for(int j=0;j<=m;j++)
			Add(h[i+j],f[i]*g[j]%mod);
	for(int i=0;i<=n+m;i++)f[i]=h[i];
}
inline void imul(ll *f,ll *g,int n,int m){
	static ll tf[N],h[N];
	for(int i=0;i<=n;i++)tf[i]=f[i];
	ll inv=qpow(g[m],mod-2);
	for(int i=n-m;i>=0;i--){
		ll q=tf[i+m]*inv%mod;h[i]=q;
		for(int j=0;j<=m;j++)
			Sub(tf[i+j],q*g[j]%mod);
	}
	for(int i=0;i<=n-m;i++)f[i]=h[i];
}
void dfs(int x,int fa){
	for(int i=0;i<=n;i++)f[x][i]=0;
	if(siz[x]==1){
		f[x][1]=1;
		return;
	}
	for(const auto &y:Gr[x])
		if(y!=fa)
			dfs(y,x);
	for(int i=0;i<=n;i++)g[i]=0;
	g[0]=1;int d=0;
	for(const auto &y:Gr[x])
		if(y!=fa)
			mul(g,f[y],d,h[y]),d+=h[y];
	for(const auto &y:Gr[x])
		if(y!=fa){
			imul(g,f[y],d,h[y]),d-=h[y];
			ll res=1;
			for(int i=1;i<=h[y];i++)if(f[y][i])
				for(int j=0;j<=d;j++)if(g[j]){
					ll pr=f[y][i]*g[j]%mod*(i*inv[j+i]%mod)%mod;
					Add(f[x][i+1],pr);
					Sub(res,pr);
				}
			Add(ans,res*siz[y]%mod);
			mul(g,f[y],d,h[y]),d+=h[y];
		}
}
void Solve(){
	cin>>n;
	init(n);
	for(int i=1;i<=n;i++)Gr[i].clear();
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		Gr[u].emplace_back(v);
		Gr[v].emplace_back(u);
	}
	dfs1(1,0);
	ans=0,dfs(1,0);
	cout<<ans<<'\n';
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _id,_Test;cin>>_id>>_Test;
	while(_Test--)Solve();
	return 0;
}
