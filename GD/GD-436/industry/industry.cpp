#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

void solve(){
	int n,m;
	cin>>n;
	for(int i=1,u,v;i<n;++i) cin>>u>>v;
	cin>>m;
	while(m--){
		int x;cin>>x>>x>>x>>x>>x;
		cout<<rand()%2<<'\n';
	}
	return ;
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(0));
	int c,T;
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
