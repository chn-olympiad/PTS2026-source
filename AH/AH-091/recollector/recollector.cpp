#include<bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
int n,a[N],add[N],zans;
vector<int>G[N];
int f(int x){
	int a=1,b=mod-2;
	while(b){
		if(b&1) a=(1ll*a*x)%mod;
		x=(1ll*x*x)%mod;b>>=1;
	}
	return a;
}
int dfs(int x,int fa){
	int sum=0,ans=0;
	for(auto i:G[x]){
		if(i==fa) continue;
		dfs(i,x);
		sum=(sum+a[i])%mod;
	}
	for(auto i:G[x]){
		if(i==fa) continue;
		ans=(ans+(((1ll*a[i]*a[i])%mod)*f(sum))%mod)%mod;
		add[i]=(add[i]+1ll*a[i]*f(sum))%mod;
	}
	return a[x]=(ans+1);
}
void tol(int x,int fa,int now,int dep){
	now=(now+add[x])%mod;
	zans=(zans+(dep+mod-now)%mod)%mod;
	for(auto i:G[x]){
		if(i==fa) continue;
		tol(i,x,now,dep+1);
	}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--){
		cin>>n;
		memset(add,0,sizeof(add));
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);tol(1,0,0,0);
		cout<<zans<<'\n';
	}
	return 0;
}
