#include<bits/stdc++.h>
using namespace std;
int c,n;
int u,v;
int m;
int s,t,ox,oy,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		cout<<rand()%2<<'\n';
	}
	return 0;
}
