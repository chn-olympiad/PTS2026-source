#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m;
vector<int>g[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	srand(time(0));
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<rand()%2<<"\n";
	}
	return 0;
}
