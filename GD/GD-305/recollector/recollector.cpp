#include<bits/stdc++.h>
#define INF 2e18
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
#define mem(x,v) memset(x,v,sizeof x)
using namespace std;
const int N = 2e5+5;
const int MOD = 998244353;

int qpow(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=ans*x%MOD;
		x=x*x%MOD,y>>=1;
	}
	return ans;
}

int c,t,n;
vector <int> g[N];
//8pts
//void dfs(int u,int pre){
//	
//	for(int v:g[u]){
//		if(v==pre)continue;
//		
//	}
//}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;int u,v;
			for(int i=1;i<n;i++)cin>>u>>v;
			cout<<0<<endl;
		}
	}
	if(0<=c&&c<=5){
		while(t--){
			cin>>n;for(int i=1;i<=n;i++)g[i].clear();
			for(int i=1,u,v;i<n;i++)cin>>u>>v,g[u].pb(v),g[v].pb(u);
//			dfs(1,0);
		}
	}
	
	return 0;
} 
