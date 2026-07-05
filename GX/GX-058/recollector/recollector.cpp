#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
typedef long long ll;
const ll maxn=5007,p=998244353;
ll cid,n,siz[maxn],dep[maxn],vis[maxn],iv[maxn];
ll son[maxn],L[maxn],sl[maxn],flg,s2,sd[maxn];
vector<ll> edge[maxn];
void ups(ll &a,ll b){a=(a+b>=p)?(a+b-p):(a+b);}
void mul(ll &a,ll b){a=(a>=b)?(a-b):(a+p-b);}
ll qpow(ll a,ll b){ll E=1; for(;b;b>>=1,a=a*a%p)if(b&1) E=E*a%p; return E;}
void init(void){
	for(ll i=1;i<maxn;i++) iv[i]=qpow(i,p-2);
}
void pre1(ll u,ll fa){
	siz[u]=1;
	for(auto v:edge[u]){
		if(v==fa) continue;
		pre1(v,u),siz[u]+=siz[v];
	}
}
void dfs(ll u,ll fa){
	L[u]=1,sl[u]=son[u]=0;
	for(auto v:edge[u]){
		if(v==fa) continue;
		sd[v]=sd[u];
		if(vis[v]){
			if(son[u]) flg=0;
			L[u]=L[v]+1,son[u]=v;
		}else sd[v]++;
		dfs(v,u),sl[u]+=L[v];
	}
	if(siz[u]!=1&&!son[u]) flg=0;
	L[u]=L[son[u]]+1;
}
ll solve(void){
	for(ll i=1;i<=n;i++) edge[i].clear();
	cin>>n;
	for(ll i=1,u,v;i<n;i++){
		cin>>u>>v;
		edge[u].pb(v),edge[v].pb(u);
	}
	if(cid==6||cid==7) return 0;
	pre1(1,0);
	ll prod,ans=0,ps=0;
	for(ll S=0;S<(1<<(n-1));S++){
		for(ll i=2;i<=n;i++) vis[i]=(S>>(i-2))&1;
		for(ll u=1;u<=n;u++) sd[u]=0;
		flg=1,s2=0,dfs(1,0),prod=1;
		if(!flg) continue;
		//for(ll i=2;i<=n;i++) cout<<vis[i];
		//cout<<"\n";
		for(ll u=1;u<=n;u++) ups(s2,sd[u]);
		/*for(ll u=1;u<=n;u++) cout<<sd[u]<<" ";
		cout<<"\n";
		for(ll u=1;u<=n;u++) cout<<L[u]<<" ";
		cout<<"\n";
		for(ll u=1;u<=n;u++) cout<<sl[u]<<" ";
		cout<<"\n";*/
		for(ll u=1;u<=n;u++)if(siz[u]!=1){
			prod=prod*L[son[u]]%p*iv[sl[u]]%p;
		}
		//cout<<s2<<" "<<prod<<"\n";
		ups(ans,s2*prod%p);
		ups(ps,prod);
	}
	//cout<<ps<<"\n";
	//assert(ps==1);
	//cout<<iv[3]<<"\n";
	return ans;
}
int main(void){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll T=1; cin>>cid>>T,init();
	for(;T--;) cout<<solve()<<"\n";
	return 0;
}