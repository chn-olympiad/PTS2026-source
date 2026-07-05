#include<bits/stdc++.h> 
using namespace std;
long long dp[1505][1505],dpf[1505][1505]
,s[10005],ans,Q=998244353,n,u,v,c,t;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			ans+=i;
		}
		cout<<ans%Q<<'\n';
		ans=0;
	}
	return 0;
}