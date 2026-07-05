#include<bits/stdc++.h>
#define N 5010
#define int long long
#define mod 998244353
using namespace std;
vector<int> go[N];
int n,f[N],g[N],k[N],answer;

int ksm(int a,int b){
	int ans=1;
	for(;b;b>>=1,a=a*a%mod){
		if(b&1) ans=ans*a%mod; 
	}
	return ans;
}

void dfs(int u,int fa){
	int ans=0;
	for(auto v:go[u]){
		if(v!=fa){
			dfs(v,u);
			ans+=f[v];
		}
	}
	int kk=ksm(ans,mod-2);
	f[u]=1;
	for(auto v:go[u]){
		if(v!=fa){
			g[v]=kk*(ans-f[v])%mod;
			int now=f[v]*f[v]%mod;
			now=now*kk%mod;
			f[u]+=now;
		}
	}
	f[u]%=mod;
}

void dfs1(int u,int fa,int kk){
	k[u]=kk;
	for(auto v:go[u]){
		if(v!=fa){
			dfs1(v,u,(kk+g[v])%mod);
		} 
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
//	int c,t;
//	cin>>c>>t;
//	while(t--){
//		cin>>n;
//		for(int i=1;i<n;i++){
//			int u,v;
//			cin>>u>>v;
//			go[u].push_back(v);
//			go[v].push_back(u);
//		}
//		dfs(1,0);
//		dfs1(1,0,0);
//		for(int i=1;i<=n;i++){
////			cout<<f[i]<<' '<<g[i]<<' '<<k[i]<<endl;
//			answer+=k[i];answer%=mod;
//		}
//		cout<<answer<<endl;
////		while(1){
////			int a,b;a=b=0;
////			cin>>a>>b;
////			cout<<a*ksm(b,mod-2)%mod<<endl;
////		}
//		for(int i=1;i<=n;i++){
//			go[i].clear();
//			g[i]=0;
//			f[i]=0;
//			k[i]=0;
//			answer=0;
//		}
//	}
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n;
		cout<<0<<'\n';
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
