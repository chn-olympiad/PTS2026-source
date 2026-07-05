#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int a[N],b[N],n,m;
void work(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i]^=a[i-1];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
		b[i]^=b[i-1];
	}
	if(a[n]==b[m]){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<1<<'\n';
	}
	else{
		cout<<"No\n";
	}


}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);	
	int T,C;
	cin>>C>>T;
	while(T--){
		work();
	}
	return 0;
}
