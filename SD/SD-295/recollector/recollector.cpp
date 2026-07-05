#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353;
int qpow(int p,int x){
	int res=1;
	while(p){
		if(p&1){
			res=(res*x)%MOD;
		}
		x=(x*x)%MOD;
		p>>=1;
	}
	return res;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	
	return 0;
}
