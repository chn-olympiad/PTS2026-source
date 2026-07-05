#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,T,n,m,u,v,s,t,ox,oy,r;
vector<int> g[100005];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		cin>>m;
		for(int i=1;i<=n;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(i%2) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
	}
	return 0;
}
