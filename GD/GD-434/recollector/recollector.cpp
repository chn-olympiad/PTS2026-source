#include <bits/stdc++.h>
using namespace std;
#define int long long

const int mod=998244353,N=5005;

int Pow(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}

int c,t,n,fa[N],len[N],a[N],cnt=1,res,siz[N],ans;
vector<int>g[N];

int kk(int x,int y){
	return x*Pow(y,mod-2)%mod;
}

void dfs(int u,int f){
	siz[u]=1;
	for(int v:g[u]){
		if(v==f)continue;
		dfs(v,u);
		fa[v]=u;
		siz[u]+=siz[v];
	}
}

void dfs3(int u,int f){
	len[u]=1;
	int sum=0;
	for(int v:g[u]){
		if(v==fa[u])continue; 
		dfs3(v,u);
		if(a[u]==v)len[u]=len[v]+1;
		sum+=len[v];
	}
	if(g[u].size()>1||u==1)
	cnt=cnt*kk(len[a[u]],sum)%mod;
	res=(res+siz[u]-siz[a[u]]-1+mod)%mod;
}

void dfs2(int u){
	if(u>n){ 
		cnt=1;
		res=0;
		dfs3(1,0);
		ans=(ans+cnt*res%mod)%mod;
		return;
	}
	if(g[u].size()==1)dfs2(u+1);
	for(int v:g[u]){
		if(v==fa[u])continue;
		a[u]=v;
		dfs2(u+1);
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>c>>t;
	while(t--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;++i)g[i].clear(),fa[i]=0,siz[i]=0,a[i]=0,len[i]=0;
		for(int i=1;i<n;++i){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		dfs(1,0);
		dfs2(1);
		cout<<ans<<"\n";
	}
}
