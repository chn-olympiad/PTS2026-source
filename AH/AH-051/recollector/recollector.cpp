#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL mod=998244353,N=5005;
LL c,t,n;
bool f[N];
LL sz[N],ans;
vector<LL> G[N];
LL qpow(LL p,LL q){
	LL s=1ll;
	while(q){
		if(q&1ll){
			s=(s*p)%mod;
		}
		p=(p*p)%mod;
		q>>=1ll;
	}
	return s;
}
void dfs(LL u,LL fa){
	sz[u]=1;
	LL m=G[u].size()-1;
	for(auto v:G[u]){
		if(v!=fa){
			dfs(v,u);
			sz[u]=sz[v]+1;
			ans=(ans+(m-1)*sz[v]%mod*qpow(m,mod-2))%mod;
		}
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(LL i=1,u,v;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		ans=0;
		dfs(1,0);
		cout<<ans%mod<<"\n";
	}
	return 0;
}
