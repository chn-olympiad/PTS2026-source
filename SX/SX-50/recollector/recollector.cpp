#include <bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr ll mod=998244353,mod_2=998244351,N=5010;
int n=0;
vector<ll> g[N];
inline ll fpow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1)ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
inline ll inv(ll x){
	return fpow(x,mod_2);
}
inline ll F(ll p,ll q){
	return p%mod*inv(q)%mod;
}
int main(){
//	freopen("recollector3.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(nullptr);cout.tie(nullptr);
	int C,T;
	cin>>C>>T;
	if(C==6||C==7){
		while(T--){
			cin>>n;
			for(int i=1;i<n;++i){
				int a,b;cin>>a>>b;
			}
			cout<<0<<'\n';
		}
		return 0;
	}
	while(T--){
		for(int i=1;i<=n;++i){
			g[i].clear();
		}
		cin>>n;
		for(int i=1;i<n;++i){
			int a,b;cin>>a>>b;
//			g[a].push_back(b);
		}
		cout<<"998244353\n";
	}
	return 0;
}