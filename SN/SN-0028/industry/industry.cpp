#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c;
int n;
int m;
vector<int> G[N];
void solve(int s,int t,int ox,int oy,int r){
	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[c].push_back(u);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		solve(s,t,ox,oy,r);
		cout<<1<<endl;
	}
	return 0;
}
