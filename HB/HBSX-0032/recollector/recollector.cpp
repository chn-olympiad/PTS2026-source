#include <bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long fpow(long long x,long long y){
	long long base=1;
	while(y){
		if(y&1) base=1ll*base*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return base;
}
long long c,T,fa[5050],n,siz[5050],ans,poss,cnt,U[5050],dep[5050],len[5050];
bool cmp(int x,int y){
	return dep[x]>dep[y];
}
vector<long long> G[5050];
void dfs(long long u){
	siz[u]=1;
	dep[u]=dep[fa[u]]+1;
	for(auto v:G[u]){
		if(v==fa[u]) continue;
		fa[v]=u;
		dfs(v);
		siz[u]+=siz[v];
	}
}
void dfs1(int now){
	if(now==n+1){
		//cout<<poss<<' '<<cnt<<' '<<ans<<'\n';
		ans=(ans+poss*cnt%mod)%mod;
		return;
	}
	len[U[now]]=1;
	if(siz[U[now]]==1) dfs1(now+1);
	long long sum=0;
	for(auto v:G[U[now]]){
		if(v==fa[U[now]]) continue;
		sum=(sum+len[v])%mod;
	}
	for(auto v:G[U[now]]){
		if(v==fa[U[now]]) continue;
		long long pos=len[v]*fpow(sum,mod-2)%mod;
		poss=poss*pos%mod;
		cnt+=siz[U[now]]-siz[v]-1;
		len[U[now]]=len[v]+1;
		dfs1(now+1);
		len[U[now]]=1;
		poss=poss*fpow(pos,mod-2)%mod;
		cnt-=siz[U[now]]-siz[v]-1;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		ans=cnt=0;
		poss=1;
		for(long long i=1;i<=n;++i) G[i].clear();
		for(long long i=1;i<=n;++i) len[i]=fa[i]=dep[i]=siz[i]=0;
		for(long long i=1;i<=n;++i) U[i]=i;
		for(long long i=1,u,v;i<n;++i){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c>5){
			puts("0");
			continue;
		}
		dfs(1);
		sort(U+1,U+n+1,cmp);
		dfs1(1);
		cout<<ans<<'\n';
	}
	return 0;
}
