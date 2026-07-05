#include<bits/stdc++.h>
using namespace std;
int T,n,m;
vector<int> e[30000];
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>T>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v; 
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<abs(abs(s-t)-r)<<'\n';
	}
	return 0;
}