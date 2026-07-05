#include<bits/stdc++.h>
#define int int64_t
using namespace std;
const int mod=998244353;
int x,y;
int chk(int x){
	return x>=mod?x-mod:x;
}
int qpow(int x,int y){
	int ret=1;
	while(y){
		if(y&1)
			ret=ret*x%mod;
		x=x*x%mod,y>>=1;
	}
	return ret;
}
int32_t main(){
	ios::sync_with_stdio(0),cin.tie(0),cin>>x>>y,cout<<x*qpow(y,mod-2)%mod;
	return 0;
}