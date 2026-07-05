#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN=5005;
void solve67(){
	cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
//	for(ll i=2;i*i<=1053;++i){
//		if(1053%i==0) cerr<<i<<','<<1053/i<<',';
//	}
//	cerr<<'\n';
//	for(ll i=1;i<=5000;++i){
//		for(ll j=1;j<=5000;++j){
//			if(i*inv(j)%MOD==549034400) cout<<i<<'/'<<j<<'\n';
//		}
//	}
	cin>>c>>T;
//	if(c==6||c==7){
//		while(T--) solve67();
//	}
	while(T--) solve();
	return 0;
}
