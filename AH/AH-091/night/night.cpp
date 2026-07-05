#include<bits/stdc++.h>
using namespace std;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		int n,m,a,b;cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a;
		for(int i=1;i<=m;i++) cin>>b;
		if(c>=12) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}
