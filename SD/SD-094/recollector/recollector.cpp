#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define mkp(a,b) make_pair(a,b)
#define pii pair<int,int>
#define mod 998244353
using namespace std;
int ksm(int a,int b){
	int now=1;
	for(;b;b>>=1,a=a*a%mod){
		if(b&1) now=now*a%mod;
	}
	return now;
}
int T;
namespace SubtaskA{
	int n;
	void solve(){
		while(T--){
			cin>>n;
			for(int i=1,u,v;i<n;i++) cin>>u>>v;
			cout<<0<<'\n';
		}
	}
};
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C;
	cin>>C>>T;
	if(C==6||C==7) {SubtaskA::solve();}
	return 0;
}
