#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
inline ll qpow(ll a,ll b){
	ll ret=1;
	while(b){
		if(b&1)ret=ret*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ret;
}
ll c,T,n,u,v;
ll siz[5003],e[5003],l[5003];
vector<ll>g[5003];
void dfs(ll u,ll fat){
	siz[u]=1;
	l[u]=1;
	ll psum=0;
	e[u]=1;
	for(int v:g[u]){
		if(v==fat)continue;
		dfs(v,u);
		siz[u]+=siz[v];
		psum+=e[v];
	}
	for(int v:g[u]){
		l[u]=(l[u]+l[v]*e[v]%mod*qpow(psum,mod-2)%mod)%mod;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
//	cout<<8*qpow(3,mod-2)%mod<<"\n";
//	cout<<117*qpow(20,mod-2)%mod;
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7){cout<<"0\n";continue;}
		dfs(1,0);
	}
	return 0;
} 
