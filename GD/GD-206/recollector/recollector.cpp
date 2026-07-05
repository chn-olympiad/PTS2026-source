#include<bits/stdc++.h>
#define ll long long
#define ull unsigned ll
#define ld long double
#define pii pair<ll,ll>
#define ve vector<ll>
#define fi first
#define se second
#define pb push_back
#define mid ((l+r)>>1)
#define lx (x<<1)
#define rx (x<<1|1)
#define pcnt __builtin_popcount
using namespace std;
const ll N=5002,P=998244353;
ll T,n,m,ans,iv[N],sz[N],tr[N],mn[N],f[N][N],g[N],h[N];
vector<ll>e[N];
ll ksm(ll x,ll y=P-2){
	ll s=1;
	while(y)y&1&&((s*=x)%=P),x=x*x%P,y>>=1;
	return s;
}
void init(){
	iv[1]=1;
	for(ll i=2;i<N;i++)
		iv[i]=(P*P-P/i*iv[P%i])%P;
}
void conv(ll*F,ll*G,ll*H,ll szf,ll szg,ll mnf,ll mng){
	fill(H,H+szf+szg+1,0);
	for(ll i=mnf;i<=szf;i++)
		for(ll j=mng;j<=szg;j++)
			(H[i+j]+=F[i]*G[j])%=P;
}
void deconv(ll*F,ll*G,ll*H,ll szg,ll szh,ll p){
	fill(H,H+szh+1,0);
	ll v=ksm(G[p]);
	for(ll i=0;i<=szh;i++){
		ll s=F[i+p],t=0;
		for(ll j=p+1;j<=min(szg,i+p);j++)
			s-=G[j]*H[i+p-j],
			++t==9&&(s%=P,(t=0));
		s%=P,H[i]=s*v%P;
	}
}
void dfs(ll x,ll y){
	sz[x]=tr[x]=1,mn[x]=n;
	for(ll i:e[x])
		if(i!=y)
			dfs(i,x),tr[x]+=tr[i],
			mn[x]=min(mn[x],mn[i]+1),
			sz[x]=max(sz[x],sz[i]+1);
	fill(f[x],f[x]+sz[x]+1,0);
	if(sz[x]==1)return f[x][1]=mn[x]=1,void();
	fill(g,g+sz[x]+1,0),g[0]=1;
	ll sum=0,sum0=0;
	for(ll i:e[x])
		if(i!=y){
			conv(f[i],g,h,sz[i],sum,mn[i],sum0),
			sum+=sz[i],sum0+=mn[i];
			for(ll j=0;j<=sum;j++)swap(g[j],h[j]);
		}
	for(ll i:e[x])
		if(i!=y){
			ll s=0,z;
			deconv(g,f[i],h,sz[i],sum-sz[i],mn[i]);
			for(ll j=1;j<=sz[i];j++){
				z=0;
				for(ll k=0,t=0;k<=sum-sz[i];k++)
					z+=f[i][j]*h[k]%P*iv[j+k],
					++t==9&&(z%=P,(t=0));
				z%=P,(z*=j)%=P;
				(f[x][j+1]+=z)%=P,(s+=z)%=P;
			}
			(ans+=(1-s)*tr[i])%=P;
		}
}
void slv(){
	cin>>n,ans=0;
	for(ll i=1;i<=n;i++)e[i].clear();
	for(ll i=1,x,y;i<n;i++)
		cin>>x>>y,e[x].pb(y),e[y].pb(x);
	dfs(1,0);
	cout<<(ans+P)%P<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T,cin>>T,init();
	while(T--)slv();
	return 0;
}