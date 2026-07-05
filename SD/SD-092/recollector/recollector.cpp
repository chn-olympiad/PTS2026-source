#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define pb push_back
#define endl "\n"
using namespace std;
const ll N=1e6+5,mod=998244353;
bool bg;
ll n,m;
ll C,T;
vector<ll> e[N];
ll f[N];
ll power(ll a,ll b){
	ll ans=1;
	for(;b;b>>=1,a=(a*a)%mod) if(b&1) ans=(ans*a)%mod;
	return ans;
}
ll an;
ll xuan[N],fu[N],bo[N];
ll ans;
void init(ll x,ll la){
	fu[x]=la;bo[x]=1;
	for(int i:e[x]){
		if(i==la)continue;
		init(i,x);
		bo[x]=0;
	}
}
namespace sub1{
	void dfs(ll x,ll la){
		f[x]=1;
		ll sum=0;
		for(int i:e[x]){
			if(i==la)continue;
			dfs(i,x);
			sum+=f[i],sum%=mod;
		}
		f[x]=f[xuan[x]]+1;
		if(xuan[x]){
//			cout<<f[xuan[x]]<<' '<<sum<<endl;
			ans*= f[xuan[x]]%mod*power(sum,mod-2)%mod;
			ans%=mod;
		}
	}
	void qj(ll x){
		if(x>n){
			ans=1;
			dfs(1,0);
			ll su=0;
			for(int i=1;i<=n;i++){
				ll x=i;
				while(fu[x]){
					if(xuan[fu[x]]!=x) su++;
					x=fu[x];
				}
			}
			an+=su*ans%mod,an%=mod;
//			for(int i=1;i<=n;i++) cout<<xuan[i]<<' ';
//			cout<<su<<" "<<ans<<endl;
//			cout<<(2*power(6,mod-2)%mod)<<endl;
			return;
		}
		if(bo[x]){ xuan[x]=0,qj(x+1);return;}
		for(int i:e[x]){
			if(i==fu[x])continue;
			xuan[x]=i,qj(x+1);
		}
	}
	void sovle(){
//		for(int i=1;i<=n;i++) 
		an=0;
		init(1,0);
		qj(1);
		cout<<an<<endl;
	}
}
namespace sub2{
	ll f[5001],sz[N];
	void dfs(ll x,ll la){
		ll sum=0;
		f[x]=1;sz[x]=1;
		for(int i:e[x]){
			if(i==la)continue;
			dfs(i,x);
			sz[x]+=sz[i];
			sum+=f[i],sum%=mod;
		}
		if(bo[x])return;
		f[x]=0;
		for(int i:e[x]){
			if(i==la)continue;
			f[x]+=(f[i]+1)*f[i]%mod*power(sum,mod-2)%mod,f[x]%=mod;
			an+=(sz[x]-sz[i]-1)*f[i]%mod*power(sum,mod-2)%mod,an%=mod;
		}
		
	}
	void sovle(){
		an=0;
		init(1,0);
		dfs(1,0);
		cout<<an<<endl;
	}
}
bool ed;
int main(){
	cin.tie(0),cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cerr<<((&ed)-(&bg))/1024.0/1024<<endl;
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].pb(v),e[v].pb(u);
//		if(C<=7){
		sub1::sovle();
//		continue;}
		
//		sub2::sovle();
	}
	return 0;
}

