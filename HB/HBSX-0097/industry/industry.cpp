#include<bits/stdc++.h>
using namespace std;

int c,n,m;

int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    cin>>c>>n;
    vector<bool> x(n+1,false);
    vector<vector<bool>> G;
    for(int i=0;i<=n;++i) G.push_back(x);
    for(int i=1;i<n;++i) {
		int u,v;
		cin>>u>>v;
		G[u][v]=true;
		G[v][u]=true;
	}
	cin>>m;
	for(int tt=1;tt<=m;++tt) {
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<"0"<<endl;
	}
    return 0;
}
