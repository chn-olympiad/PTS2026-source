#include<bits/stdc++.h>
#define ll long long
using namespace std;
mt19937 rd(time(0));
const int N=5005,mod=998244353;
int ksm(int a,int b=mod-2){int s=1;for(;b;b>>=1,a=1ll*a*a%mod)if(b&1)s=1ll*s*a%mod;return s;}
void qm(int &x,int y){x+=y;if(x>=mod)x-=mod;}
int n,sz[N],son[N],iv[N];
int head[N],cnt;struct node{int to,nxt;}e[N<<1];
void add(int u,int v){e[++cnt]={v,head[u]},head[u]=cnt;}
int f[N][N],g[N],tmp[N],ans;
void init(int u,int fa){sz[u]=1,son[u]=0;
	for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=fa){
		init(v,u),sz[u]+=sz[v];
		if(sz[v]>sz[son[u]])son[u]=v;
	}
}
void U(int u,int v){
	for(int x=0;x<=sz[u]+sz[v];x++)tmp[x]=0;
	for(int x=0;x<=sz[u];x++)for(int y=1;y<=sz[v];y++)qm(tmp[x+y],1ll*f[u][x]*f[v][y]%mod);
	sz[u]+=sz[v];
	for(int x=0;x<=sz[u];x++)f[u][x]=tmp[x];
}
void Q(int u,int v,int *f1,int *f2){
	for(int x=0;x<=sz[u];x++)if(f1[x])for(int y=1;y<=sz[v];y++)if(f2[y]){
		int res=1ll*f1[x]*f2[y]%mod;
		int tmp=res;
		res=1ll*x*iv[x+y]%mod*res%mod;
		qm(g[y],tmp),qm(g[y],mod-res);
		qm(ans,1ll*res*sz[v]%mod);
	}
}
void dfs(int u,int fa){int ct=0;
	for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=fa)ct++,dfs(v,u);
	for(int i=0;i<=sz[u];i++)g[i]=0,f[u][i]=0;
	sz[u]=0,f[u][0]=1;
	for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=fa&&v!=son[u])U(u,v);
	if(son[u])Q(u,son[u],f[u],f[son[u]]),U(u,son[u]);
	for(int i=0;i<=ct;i++)tmp[i]=0;
	for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=fa&&v!=son[u]){
		int p=0;
		for(int i=1;i<=sz[v];i++)if(f[v][i]){p=i;break ;}
		sz[u]-=sz[v];
		int iv=ksm(f[v][p]);
		for(int x=ct-1;x<=sz[u];x++){
			int res=f[u][x+p];
			for(int y=p+1;y<=min(x+p,sz[v]);y++)qm(res,mod-1ll*f[v][y]*tmp[x+p-y]%mod);
			tmp[x]=1ll*res*iv%mod;
		}
		Q(u,v,tmp,f[v]);
		sz[u]+=sz[v];
	}
	if(!ct)g[0]=1; 
	sz[u]++;
	for(int i=sz[u];i>=1;i--)f[u][i]=g[i-1];
	f[u][0]=0;
//	cout<<u<<" "<<sz[u]<<endl;
//	for(int i=1;i<=sz[u];i++)cout<<g[i-1]<<" ";
//	puts("");
}
void solve(){cnt=ans=0;
	for(int i=1;i<=n;i++)head[i]=0;
	scanf("%d",&n);
	for(int i=1,x,y;i<n;i++)scanf("%d%d",&x,&y),add(x,y),add(y,x);
	init(1,0),dfs(1,0);
	printf("%d\n",ans);
}
int main(){
//	freopen("recollector7.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=0;i<N;i++)iv[i]=ksm(i);
	int c,T; 
	scanf("%d%d",&c,&T);
	while(T--)
	solve();
	return 0;
}

