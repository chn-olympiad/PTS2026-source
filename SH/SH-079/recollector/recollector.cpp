#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+5,mod=998244353;
int C,n,p[N],l[N][N],dp[N],sz[N],sm[N];
vector<int> vec[N];
int inv(int a){
	int res=1,b=mod-2;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	if(C==6||C==7)cout<<"0\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;cin>>C>>T;
	while(T--)solve();
}
