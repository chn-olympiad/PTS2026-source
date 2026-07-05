#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=2e5+20;
const ll mod=998244353;
ll n;vector<ll> g[N];
ll dp[N];
ll dep[N];
ll l[N];
ll f[N];
ll sm[N];
bool vis[N];
ll ans=0;
ll qpow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return ans;
} 
void getdep(ll x,ll fa){
	dep[x]=dep[fa]+1;
	f[x]=fa;
	for(auto y:g[x]){
		if(y==fa) continue;
		getdep(y,x); 
	}
}
void getl(ll x,ll fa){
	if(g[x].size()==1){
		l[x]=1;
		return ;
	}
	ll sml=0;
	for(auto y:g[x]){
		if(y==fa) continue;
		getl(y,x);
		sml+=l[y];
		sml%=mod;
	}
	ll inv_sml=qpow(sml,mod-2);
	sm[x]=sml;
	for(auto y:g[x]){
		if(y==fa) continue;
//		getl(y,x);
		l[x]+=((l[y]*inv_sml)%mod)*l[y];
		l[x]%=mod;
	}
	l[x]++;
	l[x]%=mod;
//	cout<<x<<' '<<sml<<'\n';
}
void bfs(ll st){
	queue<ll> q;
	q.push(st);
	vis[st]=1;
	while(!q.empty()){
		ll u=q.front();
		q.pop();
		ll sml=qpow(sm[f[u]],mod-2);
//		cout<<u<<':'<<sml<<' ';
		dp[u]=((dp[f[u]]+1)*((((sm[f[u]]+mod-l[u])%mod)*sml)%mod))%mod+((dp[f[u]])*((l[u]*sml)%mod)%mod)%mod;
		dp[u]%=mod;
		ans+=dp[u];
//		cout<<(dp[f[u]]+1)*(((sm[f[u]]+mod-l[u])*sml)%mod)%mod<<' ';
//		cout<<ans<<'\n';
		ans%=mod;
		for(auto v:g[u]){
			if(vis[v]) continue;
			q.push(v);
			vis[v]=1;
		}
	}
}
int mian(){
	cin>>n;
	ans=0;
	for(int i=1;i<=n;i++){
		vis[i]=0;
		dep[i]=0;
		l[i]=0;
		f[i]=0;
		sm[i]=0;
		dp[i]=0;
		g[i].clear();
	}
	bool fl1=1;
	for(int i=1;i<n;i++){
		ll u,v;
		cin>>u>>v;
		if(u!=i||v!=i+1){
			fl1=0;
		}
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(fl1){
		cout<<"0\n";
		return 0;
	}
	getdep(1,0);
	getl(1,0);
	bfs(1);
	cout<<ans<<"\n";
	return 0;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
//	cout<<(1*qpow(2,mod-2))%mod<<'\n';
	ll c,t;
	cin>>c>>t;
	while(t--){
		mian();
	}
	return 0;
}
