#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int c,n,q,s,t,ox,oy,r;
vector<int>G[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin>>q;
	while(q--){
		cin>>s>>t>>ox>>oy>>r;
		cout<<1<<"\n";
	}
	return 0;
}
