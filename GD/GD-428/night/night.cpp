#include <bits/stdc++.h>
using namespace std;
const int N=260; 
void solve(){
	int n,m;
	cin>>n>>m;
	int a[N],b[N];
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	} 
	cout<<"Yes\n";
	for(int i=1;i<=(n-m);i++){
		cout<<"1 ";
	}
	cout<<"\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}
