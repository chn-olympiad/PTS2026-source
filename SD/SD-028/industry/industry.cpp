#include<bits/stdc++.h>
using namespace std;
int id,n,u,v,m,s,t,op1,op2,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>id>>n;
	for(int i=1;i<n;i++) cin>>u>>v;
	cin>>m;
	for(int i=1;i<=m;i++) {
		cin>>s>>t>>op1>>op2>>r;
		cout<<max(0,r-abs(s-t))<<'\n';
	}
	return 0;
}

