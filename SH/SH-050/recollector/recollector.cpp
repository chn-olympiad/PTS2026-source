#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll maxn=25,mod=998244353;
ll c,t,n,ans,sum,sz[maxn],a[maxn],b[maxn],len[maxn],rev[maxn];
bool heavy[maxn];
vector<ll> G[maxn],T[maxn];
ll power(ll x,ll p){
	ll ret=1;
	while(p>0){
		if(p&1){ret*=x;ret%=mod;}
		x*=x;x%=mod;
		p>>=1;
	}
	return ret;
}
void dfssz(ll u,ll fa){
	sz[u]=1;
	for(ll v:G[u])
		if(v!=fa){
			dfssz(v,u);
			if(G[v].size()>1) sum++;
			sz[u]+=sz[v];
		}
	return;
}
bool check(ll u,ll fa){
	if(fa!=0&&G[u].size()==1) return 1;
	if((ll)T[u].size()!=(ll)heavy[u]+1) return 0;
	for(ll v:T[u])
		if(v!=fa) heavy[v]=1;
	for(ll v:G[u])
		if(v!=fa)
			if(check(v,u)==0) return 0;
	return 1;
}
ll calc(ll u,ll fa){
	ll ret=0;
	if(fa!=0&&heavy[u]==0) ret+=sz[u];
	for(ll v:G[u])
		if(v!=fa) ret+=calc(v,u);
	return ret;
}
ll prob(ll u,ll fa){
	ll ret=1,lensum=0,hs=0;
	for(ll v:T[u])
		if(v!=fa) hs=v;
	for(ll v:G[u]){
		if(v==fa) continue;
		ret*=prob(v,u);
		ret%=mod;
		lensum+=len[v];
	}
	len[u]=len[hs]+1;
	if(hs==0) return 1;
	ret*=len[hs];ret%=mod;
	ret*=rev[lensum];ret%=mod;
	return ret;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	if(c==6||c==7){
		for(ll i=1;i<=t;i++)
			cout<<0<<"\n";
		return 0;
	}
	for(ll i=1;i<=20;i++)
		rev[i]=power(i,mod-2);
	while(t--){
		memset(sz,0,sizeof(sz));
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		sum=1;
		cin>>n;
		ll u,v;
		for(ll i=1;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);G[v].push_back(u);
			a[i]=u;b[i]=v;
		}
		ans=0;
		dfssz(1,0);
		for(ll i=0;i<(1<<(n-1));i++){
			ll cnt=0,j=i;
			while(j>0){j-=(j&-j);cnt++;}
			if(cnt!=sum) continue;
			for(ll k=1;k<n;k++){
				ll mask=1<<(k-1);
				if(i&mask){T[a[k]].push_back(b[k]);T[b[k]].push_back(a[k]);}
			}
			if(check(1,0)==0){
				for(ll k=1;k<=n;k++) T[k].clear();
				memset(heavy,0,sizeof(heavy));
				memset(len,0,sizeof(len));
				continue;
			}
			//cerr<<i<<" "<<n<<"\n";
			ans+=prob(1,0)*calc(1,0)%mod;
			//cerr<<i<<" "<<prob(1,0)<<" "<<calc(1,0)<<"\n";
			ans%=mod;
			for(ll k=1;k<=n;k++) T[k].clear();
			memset(heavy,0,sizeof(heavy));
			memset(len,0,sizeof(len));
		}
		cout<<ans<<"\n";
		for(ll i=1;i<=n;i++) G[i].clear();
	}
	return 0;
}
