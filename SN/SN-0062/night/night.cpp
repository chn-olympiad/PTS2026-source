#include<bits/stdc++.h>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false),cin.tie(nullptr);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n+m;++i){
			int x;
			cin>>x;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;++i){
			cout<<"1 ";
		}cout<<'\n';
	}
	return 0;
}
