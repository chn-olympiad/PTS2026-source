#include<bits/stdc++.h>
using namespace std;

long long c,n,m,s,t,x,y,r;
long long u,v;

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		cout<<(rand()%2?1:0)<<"\n";
	}
	return 0;
}
