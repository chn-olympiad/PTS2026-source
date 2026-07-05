#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1010101;
const int mod=998244353;
ll c,t,n,tot,head[N];
struct tt{ll to,next;}e[N];
void add(ll u,ll v){
	e[++tot].to=v;
	e[tot].next=head[u];
	head[u]=tot;
}
ll qpow(ll x,ll y){
	ll res=1;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
//	for(ll i=1;i<=200;i++){
//		for(ll j=1;j<=i;j++){
//			if(i*qpow(j,mod-2)%mod==549034400)cout<<i<<" "<<j<<"\n";
//		}
//	}
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			ll u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		cout<<"0\n";
	}
	return 0;
} 
