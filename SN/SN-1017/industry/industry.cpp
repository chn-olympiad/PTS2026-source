#include <bits/stdc++.h>
using namespace std;

const int maxn=1e5+5;
int n,m,c;
set<int> a[maxn];
vector<int> G[maxn];

void solve(){
	cin>>n;
	for (int i=1;i<=n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin>>m;
	while (m--){
		int s,t,a,b,r;
		cin>>s>>t>>a>>b>>r;
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	for (cin>>c;;)
	solve();
	return 0;
}
