#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
long long ksm(long long p,int q){
	long long ans=1;
	while(q){
		if(q&1)ans=ans*p%mod;
		p=p*p%mod,q>>=1;
	}
	return ans;
}
void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
const int N=5005;
long long iv[N];
int sz[N],f[N][N],g[N],h[N],w[N],id,T,n,ans;//i为根,链长为j的概率
vector<int>eg[N];
void merge(int *a,int x,int *b,int y){
	for(int i=0;i<=x+y;i++)g[i]=0;
	for(int i=0;i<=x;i++)for(int j=0;j<=y;j++)add(g[i+j],1ll*a[i]*b[j]%mod);
	for(int i=0;i<=x+y;i++)a[i]=g[i];
}
void split(int *a,int x,int *b,int y){
	while(b[y]==0)y--;
	long long iv=ksm(b[y],mod-2);
	for(int i=0;i<=x;i++)g[i]=a[i];
	for(int i=x-y;i>=0;i--){
		h[i]=g[i+y]*iv%mod;
		for(int j=0;j<=y;j++){
			g[i+j]=(g[i+j]-h[i]*1ll*b[j]%mod+mod)%mod;
		}
	}
}
void dfs(int u,int fa){
	sz[u]=0;f[u][0]=1;
	int son=0;
	for(auto v:eg[u]){
		if(v==fa)continue;
		dfs(v,u);
		merge(f[u],sz[u],f[v],sz[v]);
		sz[u]+=sz[v];son++;
	}
	if(son==0){
		f[u][0]=0,f[u][1]=1;sz[u]=1;
		return ;
	}
	for(auto v:eg[u]){
		if(v==fa)continue;
		split(f[u],sz[u],f[v],sz[v]);
		//求出h数组
		for(int i=1;i<=sz[v];i++){
			for(int j=sz[u]-sz[v];j>=0;j--){
				long long p=f[v][i]*1ll*h[j]%mod*i%mod*iv[i+j]%mod;
				add(ans,p*(sz[u]-sz[v])%mod);
				add(w[i+1],p);
			}
		}
	}
	sz[u]++;
	for(int i=0;i<=sz[u];i++)f[u][i]=w[i],w[i]=0;
}
int a[5005],b[5005];
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++)iv[i]=ksm(i,mod-2);
	scanf("%d %d",&id,&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			eg[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d %d",&u,&v);
			eg[u].push_back(v);
			eg[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		printf("%d\n",ans);
	}
	return 0;
}