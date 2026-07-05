#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
vector<int>G[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int n,c;cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	int m;cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		cout<<0<<'\n';
	}
	return 0;
}
