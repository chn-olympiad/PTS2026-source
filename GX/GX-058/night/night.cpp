#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
typedef long long ll;
const ll maxn=5007,p=998244353,ee=1e18;
ll cid,n,m,a[maxn],b[maxn];
namespace T1{
	ll op[maxn],q[maxn],hd,tl;
	bool check(void){
		hd=2*n,tl=3*n-1;
		for(ll i=hd;i<=tl;i++) q[i]=a[i-hd+1];
		//for(ll i=1;i<=n-m;i++) cout<<op[i];
		//cout<<"\n";
		//for(ll i=hd;i<=tl;i++) cout<<q[i]<<" ";
		//cout<<"\n";
		for(ll i=1;i<=n-m;i++){
			if(op[i]==0){
				tl++,q[tl]=q[hd]^q[hd+1];
				hd+=2;
			}else{
				hd--,q[hd]=q[tl]^q[tl-1];
				tl-=2;
			}
		}
		//for(ll i=hd;i<=tl;i++) cout<<bitset<6>(q[i])<<" ";
		//cout<<"\n";
		for(ll i=hd;i<=tl;i++)if(q[i]!=b[i-hd+1]) return 0;
		return 1;
	}
	void solve(void){
		for(ll S=0;S<(1<<(n-m));S++){
			for(ll i=1;i<=n-m;i++) op[i]=S>>(i-1)&1;
			if(check()){
				cout<<"Yes\n";
				for(ll i=1;i<=n-m;i++) cout<<op[i]+1<<" ";
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}
}
void solve(void){
	cin>>n>>m;
	for(ll i=1;i<=n;i++) cin>>a[i];
	for(ll i=1;i<=m;i++) cin>>b[i];
	if(cid<=2) T1::solve();
	else if(cid==3){
		ll s=0;
		for(ll i=1;i<=n;i++) s^=a[i];
		if(s!=b[1]) return cout<<"No\n",void();
		cout<<"Yes\n";
		for(ll i=1;i<=n-1;i++) cout<<"1 ";
		cout<<"\n";
	}
}
int main(void){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll T; cin>>cid>>T;
	for(;T--;) solve();
	return 0;
}