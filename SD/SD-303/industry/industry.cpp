#include <stdio.h>
#include <bits/stdc++.h>

#define ll long long
using namespace std;

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	bool map[n+1][n+1];
	memset(map,0,sizeof(map));
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		map[u][v]=true;
		map[v][u]=true;
	}
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<rand()<<'\n';
	}
	return 0;
}
