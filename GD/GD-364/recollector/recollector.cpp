#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,u,v,ck=1;
int mod=998244353;
vector<int>vis[201010];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		ck=1;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			vis[u].push_back(v);
			vis[v].push_back(u);
			if(!(u==i&&v==i+1))ck=0;
		}
		if(ck){
			cout<<n*(n-1)/2%mod<<endl;
			continue;
		}
	}
	return 0;
}
