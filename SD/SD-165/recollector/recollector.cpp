#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
vector<int>g[5005];
int siz[5005],zl[5005],ny[5005],f[5005],zlc[5005];
long long mi(int a,int b){
	if(b==0)return 1;
	long long t=mi(a,b/2);
	t=t*t%mod;
	if(b&1)return t*a%mod;
	return t;
}
int dfs(int u,int fa){
	siz[u]=1;
	f[u]=fa;
	for(auto it:g[u]){
		if(it!=fa){
			dfs(it,u);
			siz[u]+=siz[it];
		}
	}
}
int sum=0,res=1,ans=0;
void js(int u){
	int tot=0;
	for(auto it:g[u]){
		if(it!=f[u]){
			js(it);
			tot+=zlc[it];
		}
	}
	zlc[u]=zlc[zl[u]]+1;
	if(g[u].size()==1)return;
	res=1ll*res*ny[tot]%mod*zlc[zl[u]]%mod;
	for(auto it:g[u]){
		if(it!=f[u]&&it!=zl[u]){
			sum+=siz[it]%mod;
			sum%=mod;
		}
	}
}
void ddf(int u){
	if(u==0){
		res=1;
		sum=0;
		js(1);
		ans+=1ll*sum*res%mod;
		ans%=mod;
		return;
	}
	zl[u]=0;
	if(g[u].size()==1)ddf(u-1);
	for(auto it:g[u]){
		if(it!=f[u]){
			zl[u]=it;
			ddf(u-1);
		}
	}
}
void work(){
	int n;
	cin>>n;
	ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	ddf(n);
	cout<<ans<<"\n";
	for(int i=1;i<=n;i++)g[i].clear();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=5000;i++)ny[i]=mi(i,mod-2);
	while(t--){
		work();
	}
	return 0;
}

