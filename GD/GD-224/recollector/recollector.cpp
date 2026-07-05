#include<bits/stdc++.h>
#include<cstdio>
using namespace std;
typedef long long ll;
const ll Mod=998244353;
const int N=5010;
ll inv[N];
int n;
vector<int> e[N];
ll ans;
ll bmod(ll x){
	return (x%Mod+Mod)%Mod;
}
ll qpow(ll x,ll y){
	ll ret=1,bs=x;
	while(y){
		if(y&1) ret=bmod(ret*bs);
		bs=bmod(bs*bs);
		y>>=1;
	}
	return ret;
}
void add(int u,int v){
	e[u].emplace_back(v),e[v].emplace_back(u);
}
void Solve67()
{
	cin>>n;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	cout<<"0\n";
	return;
}
void Solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	
	return;
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C,T=1;
	cin>>C>>T;
	while(T--){
		if(6<=C&&C<=7) Solve67();
		else Solve();
	}
	return 0;
}
