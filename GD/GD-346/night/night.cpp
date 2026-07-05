#include<bits/stdc++.h>
using namespace std;
#define File(x) (freopen(x".in","r",stdin),freopen(x".out","w",stdout))
#define int long long
const int N=2e5+5,mod=998244353;
int qpow(int a,int b=mod-2){
	int ans=1,mul=a;
	while(b){
		if(b%2==1)ans=ans*mul%mod;
		mul=mul*mul%mod;
		b/=2;
	}
	return ans;
}
signed main(){
	File("recollector");
	for(int i=1;i<=100000;i++){
		if((549034400*i%mod)<=1000){
			int d1=549034400*i%mod,d2=i;
			int g=__gcd(d1,d2);
			cout<<d1/g<<"/"<<d2/g<<"\n";
		}
	}
	return 0;
}