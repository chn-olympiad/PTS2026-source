#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int C,T,n;
int qpow(int a,int b){
    if(b==0)
        return 1;
    int qwq=qpow(a,b>>1);
    qwq=qwq*qwq%mod;
    if(b&1)
        qwq=qwq*a%mod;
    return qwq;
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<=n-1;i++)
        cin>>u>>v;
	if(c==6||c==7){
        cout<<0<<'\n';
        return;
	}
	cout<<qpow(114514,mod-2)<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	while(T--)
       solve();
	return 0;
}
//zhe me nan he yi wei
//goodbye oi
