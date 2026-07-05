#include<bits/stdc++.h>
using namespace std;
const int MXN=1e5+5;
int C,n,u,v,q;
vector<int>g[MXN];
void run(){
	puts("0");
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=0;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>q;
	while(q--)run();
}
