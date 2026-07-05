#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back
inline ll read(){ ll x; scanf("%lld",&x); return x;}

int cid;
const int mod = 998244353;
inline int qpow(int a,int b){
	int ans=1, base=a;
	while(b){
		if(b&1) ans=1ull*ans*base%mod;
		base=1ull*base*base%mod;
		b>>=1;
	}
	return ans;
}
void procedure(){

}
int main(){
	// assert(freopen("recollector.in","r",stdin));
	// assert(freopen("recollector.out","w",stdout));

	cout<<INV	
}