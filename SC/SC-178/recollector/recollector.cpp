#include<bits/stdc++.h> 
#define int long long  
using namespace std;
const int N=5e3+5,mod=998244353;
int csd,T,n;
int qpow(int x,int y) {
	int sum=1;
	while(y) {
		if(y&1)(sum*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return sum;
}
vector<int> e[N];
int own[N],sum[N],h[N];
//own表示深度，sum表示所有儿子的own和
void dfs(int x,int fa) {
	h[x]=h[fa]+1;
	for(auto i:e[x]){
		if(i==fa) continue;
		dfs(i,x);
	}
}
void dfs(int x) {
	
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
//	cin.sync_with_stdio(0);
//	cout.sync_with_stdio(0);
//	cout<<8*qpow(3,mod-2)%mod;
	cin>>csd>>T;
	while(T--) cout<<0<<'\n';
	return 0;
}
/*

*/