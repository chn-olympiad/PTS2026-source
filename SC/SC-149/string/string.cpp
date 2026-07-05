//我是只想把代码拿下来调
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=200;
int fast_pow(int x,int y=mod-2){
	int ans=1;
	while(y){
		if(y&1)
			(ans*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return ans;
}
int di(int x,int y){
	return x*fast_pow(y)%mod;
}
int n,m,l[N],f[N],g[N][N],ml[N],fp[N],fi[N];
int pre[N][N][N],bac[N][N][N];
struct node{
	int v,id;
};
vector<node>e[N];
void init(){
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		e[i].clear();
		ml[i]=l[i]=0;
		memset(g[i],0,sizeof(g[i]));
	}
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%lld%lld",&u,&v);
		e[u].push_back({v,i});
		e[v].push_back({u,i});
	}
}
void dfs1(int u,int fa){
	l[u]=1;
	memset(pre[u],0,sizeof(pre[u]));
	for(unsigned int t=0;t<e[u].size();t++){
		node o=e[u][t];
		if(o.v==fa){
			for(int i=l[u];i>=0;i--)
				pre[u][t][i]=(t==0?i==0:pre[u][t-1][i]);
			continue;
		}
		dfs1(o.v,u);
		l[u]=max(l[u],l[o.v]+1);
		ml[u]+=l[o.v];
		fp[o.v]=u;
		fi[o.v]=t;
		for(int i=ml[u];i>=0;i--){
			for(int j=max(i,l[o.v]);j>=1;j--)
				(pre[u][t][i]+=(t==0?i==j:pre[u][t-1][i-j])*g[o.v][j-1])%=mod;
		}
	}
	for(unsigned int t=e[u].size()-1;;t--){
		node o=e[u][t];
		if(o.v==fa){
			for(int i=l[u];i>=0;i--)
				bac[u][t][i]=(t==e[u].size()-1?i==0:bac[u][t+1][i]);
			continue;
		}
		for(int i=ml[u];i>=0;i--){
			for(int j=max(i,l[o.v]);j>=1;j--)
				(bac[u][t][i]+=(t==e[u].size()-1?i==j:bac[u][t+1][i-j])*g[o.v][j-1]%mod)%=mod;
		}
		if(t==0)
			break;
	}
	for(unsigned int t=0;t<e[u].size();t++){
		int v=e[u][t].v;
		if(v==fa)
			continue;
		for(int i=0;i<=ml[v];i++){
			if(t==0){
				for(int r=0;r<=ml[u]-ml[v];r++)
					(g[u][i+r]+=g[v][i]*(t==e[u].size()-1?i==0:bac[u][t+1][r])%mod*di(i,i+r)%mod)%=mod;
				continue;
			}
			if(t==e[u].size()){
				for(int r=0;r<=ml[u]-ml[v];r++)
					(g[u][i+r]+=g[v][i]*(t==0u?i==0:pre[u][t-1][r])%mod*di(i,i+r)%mod)%=mod;
				continue;
			}
			for(int l=0;l<=ml[u]-ml[v];l++)
				for(int r=0;r<=ml[u]-ml[v]-l;r++)
					(g[u][i+r+l]+=g[v][i]*pre[u][t-1][l]%mod*bac[u][t+1][r]%mod*di(i,i+r)%mod)%=mod;
		}
	}
}
int tong[N],tong2[N];
int dfs2(int v){
	if(v==1)
		return 0;
	int u=fp[v];
	unsigned int t=fi[v];
	for(int i=0;i<=ml[v];i++){
		tong[i]=f[i];
		tong2[i]=0;
	}
	for(int i=0;i<=ml[v];i++){
		if(t==0){
			for(int r=0;r<=ml[u]-ml[v];r++)
				(tong2[i+r]+=tong[i]*(t==e[u].size()-1?i==0:bac[u][t+1][r])%mod*di(i,i+r)%mod)%=mod;
			continue;
		}
		if(t==e[u].size()){
			for(int r=0;r<=ml[u]-ml[v];r++)
				(tong2[i+r]+=tong[i]*(t==0u?i==0:pre[u][t-1][r])%mod*di(i,i+r)%mod)%=mod;
			continue;
		}
		for(int l=0;l<=ml[u]-ml[v];l++)
			for(int r=0;r<=ml[u]-ml[v]-l;r++)
				(tong2[i+r+l]+=tong[i]*pre[u][t-1][l]%mod*bac[u][t+1][r]%mod*di(i,i+r)%mod)%=mod;
	}
	int P=0;
	for(int i=0;i<=ml[u];i++)
		(P+=tong2[i])%=mod;
	int ans1=P*dfs2(u)%mod;
	swap(tong2,f);
	int now=v;
	for(unsigned int t=0;t<e[u].size();t++){
		int v=e[u][t].v;
		if(v==now)
			continue;
		for(int i=0;i<=ml[v];i++){
			if(t==0){
				for(int r=0;r<=ml[u]-ml[v];r++)
					(f[i+r]+=tong[i]*(t==e[u].size()-1?i==0:bac[u][t+1][r])%mod*di(i,i+r)%mod)%=mod;
				continue;
			}
			if(t==e[u].size()){
				for(int r=0;r<=ml[u]-ml[v];r++)
					(f[i+r]+=tong[i]*(t==0u?i==0:pre[u][t-1][r])%mod*di(i,i+r)%mod)%=mod;
				continue;
			}
			for(int l=0;l<=ml[u]-ml[v];l++)
				for(int r=0;r<=ml[u]-ml[v]-l;r++)
					(f[i+r+l]+=tong[i]*pre[u][t-1][l]%mod*bac[u][t+1][r]%mod*di(i,i+r)%mod)%=mod;
		}
	}
	return ans1+(1+mod-P)*dfs2(u)%mod;
}
void work(){
	int anss=0;
	dfs1(1,0);
	for(int k=1;k<=n;k++){
		for(int i=0;i<=ml[k];i++)
			f[i]=g[k][i];
		int now=dfs2(k);
		printf("%lld\n",now);
		(anss+=now)%=mod;
	}
	printf("%lld\n",anss);
}
signed main(){
	freopen("recollector.in","r",stdin);
	int c,t;
	scanf("%lld%lld",&c,&t);
	while(t--){
		init();
		work();
	}
	return 0;
}