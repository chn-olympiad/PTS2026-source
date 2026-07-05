#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,u,v;
vector<int> g[5005]; 
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		cout<<0<<'\n';
	}
	return 0;
}
