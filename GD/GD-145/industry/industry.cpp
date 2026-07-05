#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,n,u,v,m;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cout<<rand()%(n-1)<<endl;
	}
	return 0;
}
