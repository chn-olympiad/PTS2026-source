#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+9;
ll n,d[N];
vector<int> to[N];
void dfs(ll u,ll fa){
	d[u]=d[fa]+1;
	for(int i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa) continue;
		dfs(v,u);
	}
	return;
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		ll u,v;cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	int q;cin>>q;
	while(q--){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		dfs(s,0);
		if(d[t]>r) cout<<"0\n";
		else cout<<"1\n";
	}
	return 0;
}
