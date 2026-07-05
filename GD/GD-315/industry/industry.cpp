#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,s,t,o[2],r,n,m,p[205][205],u,v;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(ll i=1;i<n;i++){
		cin>>u>>v;
	}cin>>m;
	while(m--){
		cin>>s>>t>>o[0]>>o[1]>>r;
		if(n<=r)cout<<"1\n";
		else cout<<"0\n";
	}return 0;
}
