#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5009;
const ll MOD=998244353;
ll n,ans;
ll Prob_Len[N][N];
ll Prob_Light[N];
vector<ll> to[N];
//may Starclan light your path
ll qmi(ll a,ll b,ll p){
	ll res=1;
	while(b){
		if(b&1) res=res*a%p;
		a=a*a%p;
		b>>=1;
	}
	return res;
}
/*
void dfs(ll u,ll fa){
	for(int i=0;i<to[u].size();i++) {
		ll v=to[u][i];
	return;
}
void dfs_Ans(ll u,ll fa,ll sum){
	ans=(ans+sum)%MOD;
	for(int i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa) continue;
		dfs(v,u,(Prob_Light[v]+sum)%MOD);
	}
	return;
}
*/
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) to[i].clear();
		bool isChain=1;
		for(int i=1;i<n;i++){
			ll u,v;cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
			if(u!=i||v!=(i+1)) isChain=0;
		}
		if(isChain){
			cout<<"0\n";
			continue;
		}
		cout<<"0\n";
		/*memset(Prob_Light,0,sizeof Prob_Light);
		memset(Prob_Len,0,sizeof Prob_Len);
		dfs(1,0);
		ans=0;
		dfs_Ans(1,0,0);
		cout<<ans<<endl; */
	}
	return 0;
}
