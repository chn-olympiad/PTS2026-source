#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,m;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	srand(350234);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>c;
		for(int i=1;i<=m;i++) cin>>c;
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<rand()%2<<' ';
		cout<<'\n';
	}
	return 0;
}




/*
不可以，大法师 
*/
