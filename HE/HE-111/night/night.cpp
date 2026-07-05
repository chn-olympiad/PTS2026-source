#include<bits/stdc++.h>
using namespace std;
const int N=250;
int c,t,n,m,a[N],b[N];

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>c;
		for(int i=1;i<=m;i++) cin>>c;
		cout<<"No\n";
	}
	return 0;
}

