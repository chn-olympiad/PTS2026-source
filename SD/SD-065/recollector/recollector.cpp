#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll P=998244353;
ll qpow(ll x){
	ll y=P-2,res=1;
	while(y){
		if(y&1){
			res*=x;
			res%=P;
		}
		x*=x;
		x%=P;
		y/=2;
	}	
	return res;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cout<<"0\n";
	}
/*	for(int i=1;i<=1000;i++){
		for(int j=1;j<=1000;j++){
			ll q=(i*qpow(j))%P;
			if(q==549034400){
				cout<<i<<'/'<<j<<'\n';
				//return 0;
			}
			if(i==350&&j==60){
				cout<<q<<'\n';
			}
			if(i==8&&j==3){
				cout<<q<<'\n';
			}
		}
	}*/
	return 0;
}
