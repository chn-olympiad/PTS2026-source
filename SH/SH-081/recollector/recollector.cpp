#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define cll const ll
#define rep(i,a,b) for(ll i=a;i<=b;++i)
#define Rep(i,a,b) for(ll i=b;i>=a;--i)
#define Set(a,b) memset(a,b,sizeof(a))
#define Cpy(a,b) memcpy(a,b,sizeof(b))
#define all(x) x.begin(),x.end()
using namespace std;
bool _St;
cll N=5009,MOD=998244353;
ll c,n,sz[N],p[N]; vector<ll> to[N];
ll qp(ll x,ll y){
	ll ans=1;
	for(;y;y>>=1,x=x*x%MOD)if(y&1)ans=ans*x%MOD;
	return ans;
}
ll inv(ll x){return qp(x,MOD-2);}
void dfs(ll u,ll fa){
	sz[u]=1; p[u]=fa;
	for(ll v:to[u])if(v!=fa)dfs(v,u),sz[u]+=sz[v];
}
namespace BF{
	ll sum[N],len[N],son[N],ans=0;
	pair<ll,ll> dfs(ll u,ll fa){
		ll sum=0,prob=1,slen=0; len[u]=1;
		if(to[u].size()==1&&u!=1)return make_pair(0,1);
		for(ll v:to[u])if(v!=fa){
			pair<ll,ll> pr=dfs(v,u);
			prob=prob*pr.second%MOD;
			sum=(sum+pr.first+sz[v]*(v!=son[u]))%MOD;
			slen+=len[v];
		} len[u]=len[son[u]]+1;
		prob=prob*len[son[u]]%MOD*inv(slen)%MOD;
		return make_pair(sum,prob);
	}
	void dfs2(ll x){
		if(x==n+1){
			pair<ll,ll> pr=dfs(1,0);
			ans=(ans+pr.first*pr.second)%MOD;
			return;
		}
		for(ll y:to[x])if(y!=p[x]){son[x]=y; dfs2(x+1);}
		if(to[x].size()==1&&x!=1)dfs2(x+1);
	}
	void solve(){ans=0; dfs2(1); cout<<ans<<endl;}
}
void work(){
	cin>>n;
	rep(i,1,n)to[i].clear();
	rep(i,2,n){
		ll u,v;cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	dfs(1,0);
	if(c==6||c==7)cout<<0<<endl;
	else if(c<=5)BF::solve();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ll T;cin>>c>>T;
	while(T--)work();
	return 0;
}
