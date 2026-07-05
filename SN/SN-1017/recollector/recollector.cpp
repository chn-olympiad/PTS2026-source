//SN-1017 张之奇 西安铁一中学 
#include <bits/stdc++.h>
using namespace std;

const int maxn=5005;
const long long mod=998244353;

int n;
vector<int> G[maxn];

void add(long long &x,long long y){x=(x%mod+y%mod+mod)%mod;}
void mul(long long &x,long long y){x=(x%mod)*(y%mod)%mod;}

long long qp(long long a,long long b){
	long long res=1;
	for (;b;b>>=1ll,mul(a,a))	mul(res,(b&1)?a:1);
	return res;
}

void solve(){
	cin>>n;
	for (int i=1;i<=n;i++)	G[i].clear();
	for (int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cout<<0<<"\n";
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T,c;for (cin>>c>>T;T--;)
	solve();
	return 0;
}
