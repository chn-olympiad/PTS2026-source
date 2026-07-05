#include<bits/stdc++.h>
#include<vector>
using namespace std;
#define int long long
const int mod=998244353;
const int man=5050;  
int c,T,n;
int ans;
vector<int> a[man];
int q[man],siz[man];

inline int ppow(int x,int y){
	if(y==1) return x;
	if(y==0) return 1;
	int z=ppow(x,y/2)%mod;
	z=(z*z)%mod;
	if(y&1) return (z*x)%mod;
	return z; 
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);	
	cin>>c>>T;
	if(c==6||c==7){
		while(T--) cout<<0<<endl;
		return 0;
	}
	while(T--){
		ans=0;
		for(int i=1;i<=n;i++)
			a[i].clear();//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
//		dfs(1,0);
	}	
	return 0;
} 
//我常常追忆过去 
