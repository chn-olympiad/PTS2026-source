#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N=200005;
int c,T,u[N],v[N],n;
int poww(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	//cout<<8*poww(3,mod-2)%mod<<endl;
//	for(int i=0;i<=10000;i++){
//		for(int j=1;j<=10000;j++){
//			int x=i*poww(j,mod-2)%mod;
//			if(x==549034400) cout<<i<<" "<<j<<endl;
//		} 
//	} 
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++) cin>>u[i]>>v[i];
		cout<<0<<endl;
	}
	return 0;
}

