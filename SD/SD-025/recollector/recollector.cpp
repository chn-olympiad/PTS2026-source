#include<bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
long long quick_pow(long long x,int k=mod-2){
	long long res=1;
	while(k){
		if(k&1)
			res=res*x%mod;
		x=x*x%mod;
		k>>=1;
	}
	return res;
}
long long f[N][N],g[N][N],h[N][N],ans,ff[N],gg[N],inv[N],front[N],back[N];
int C,t,n,siz[N],dis[N],hh[N][N];
vector<int>e[N];
inline void calc(int u){
	front[0]=1;
	for(int i=1;i<=dis[u];i++){
		front[i]=front[i-1];
		if(h[u][i]!=0)
			front[i]=front[i]*h[u][i]%mod;
	}
	back[dis[u]+1]=1;
	for(int i=dis[u];i>=1;i--){
		back[i]=back[i+1];
		if(h[u][i]!=0)
			back[i]=back[i]*h[u][i]%mod;
	}
	long long mul=quick_pow(front[dis[u]]);
	for(int i=1;i<=dis[u];i++)
		if(h[u][i])
			hh[u][i]=mul*front[i-1]%mod*back[i+1]%mod;
}
void dfs(int u,int fa){
	dis[u]=siz[u]=1;
	for(auto v:e[u]){
		if(v==fa)
			continue;
		dfs(v,u);
		dis[u]=max(dis[u],dis[v]+1);
		siz[u]+=siz[v];
		(ans+=siz[v])%=mod;
	}
	for(int i=0;i<=siz[u];i++)
		f[u][i]=g[u][i]=0;
	for(int i=0;i<=dis[u];i++)
		h[u][i]=hh[u][i]=0;
	g[u][0]=1;
	int s=0;
	for(auto v:e[u]){
		if(v==fa)
			continue;
		for(int i=0;i<N;i++)
			ff[i]=gg[i]=0;
		for(int i=0;i<=s;i++)
			for(int j=0;j<=dis[v];j++){
				(ff[i+j]+=f[u][i]*h[v][j]+g[u][i]*h[v][j]%mod*j%mod*siz[v])%=mod;
				(gg[i+j]+=g[u][i]*h[v][j])%=mod;
			}
		swap(f[u],ff);
		swap(g[u],gg);
		s+=dis[v];
	}
	if(e[u].size()+(u==1)==1)
		h[u][1]=1;
	else{
		for(auto v:e[u]){
			if(v==fa)
				continue;
			fill(gg,gg+s+1,0);
			int p=0;
			for(int i=0;i<=dis[v];i++)
				if(h[v][i]){
					p=i;
					break;
				}
			for(int i=p;i<=s;i++){
				if(i-p>s-dis[v])
					break;
				long long val=g[u][i];
				for(int j=min(i,dis[v]);j>p;j--)
					(val-=gg[i-j]*h[v][j])%=mod;
				gg[i-p]=val*hh[v][p]%mod;
			}
			for(int i=0;i<=s-dis[v];i++)
				for(int j=0;j<=dis[v];j++)
					(h[u][j+1]+=gg[i]*h[v][j]%mod*j%mod*inv[i+j])%=mod;
		}
	}
	calc(u);
	for(int i=0;i<=s;i++)
		(ans-=f[u][i]*inv[i])%=mod;
}
void clear(){
	for(int i=0;i<=n;i++)
		e[i].clear();
	ans=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++)
		inv[i]=quick_pow(i);
	cin>>C>>t;
	while(t--){
		cin>>n;
		clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		cout<<(ans+mod)%mod<<endl;
	}
	return 0;
}
