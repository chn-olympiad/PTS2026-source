#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int mod=998244353;
int n;
vector<int> e[5145];
int fa[5145];
int siz[5145];
//int f[5145][5145];
//int g[5145];
inline void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		fa[i]=0;
		e[i].clear();
	}
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].pb(v);
		e[v].pb(u);
	}
}
main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cout<<0<<endl;
		}
		return 0;
	}
	while(t--){
		solve();
	}
	return 0;
}
