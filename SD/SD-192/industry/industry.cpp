#include<cstdio>
#include<iostream>
#define int long long
using namespace std;
const int N=2e5+5,INF=1e9;
int c,n,u,v,m,s,t,ox,oy,r;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s+t+ox+oy+r)%2<<"\n";
	}
	return 0;
}

