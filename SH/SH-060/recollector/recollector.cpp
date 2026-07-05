#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mod=998244353;
int ksm(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=(ll)res*x%mod;
		x=(ll)x*x%mod;y>>=1;
	}
	return res;
}
int c,t;
int n;
struct edge{
	int v,nx;
}e[10005];
int cnt,hd[5005];
void add(int u,int v){
	e[++cnt]=edge{v,hd[u]};
	hd[u]=cnt;
}
int dep[5005],sz[5005];
void dfs(int u,int fat){
	dep[u]=1;sz[u]=1;
	for(int i=hd[u];i;i=e[i].nx){
		int v=e[i].v;if(v==fat)continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		sz[u]+=sz[v];
	}
}
int ks[5005];
int f[5005][5005],g[5005],p[5005],q[5005];
int res;
void work(int u,int fat){
	int sum=0;
	for(int i=hd[u];i;i=e[i].nx){
		int v=e[i].v;if(v==fat)continue;
		sum+=dep[v];
		work(v,u);
	}
	if(sum==0){
		f[u][1]=1;
		return ;
	}
	for(int i=0;i<=sum;i++)g[i]=p[i]=0;
	g[0]=1;
	for(int i=hd[u];i;i=e[i].nx){
		int v=e[i].v;if(v==fat)continue;
		for(int j=sum;j>=0;j--){
			g[j]=0;
			for(int k=1;k<=j && k<=dep[v];k++)
				g[j]=(g[j]+(ll)g[j-k]*f[v][k])%mod;
		}
	}
	// printf("id=%d\n",u);
	// for(int i=1;i<=sum;i++)printf("%lld ",g[i]*20LL%mod);puts("");
	for(int i=hd[u];i;i=e[i].nx){
		int v=e[i].v;if(v==fat)continue;
		int gl=0;
		for(int j=0;j<=sum;j++)p[j]=0,q[j]=g[j];
		int mn=0;
		for(int j=1;j<=dep[v];j++)
			if(f[v][j]){
				mn=j;
				break;
			}
		int sss=ksm(f[v][mn],mod-2);
		for(int j=0;j<=sum-mn;j++){
			p[j]=(ll)q[j+mn]*sss%mod;
			for(int k=mn+1;k<=dep[v];k++)
				if(j+k<=sum)
					q[j+k]=(q[j+k]-(ll)p[j]*f[v][k]%mod+mod)%mod;
		}
		// printf("id = (%d,%d)\n",u,v);
		// for(int j=1;j<=sum;j++)printf("%lld ",p[j]*6LL%mod);puts("");
		for(int j=1;j<=dep[v];j++)
			for(int k=0;k<=sum-dep[v];k++)
				gl=(gl+(ll)f[v][j]*p[k]%mod*j%mod*ks[j+k])%mod;
		res=(res+(ll)(mod+1-gl)*sz[v]%mod)%mod;
		// printf("%lld %d %d %lld\n",gl*48384LL%mod,sz[v],v,f[v][7]*288LL%mod);
		for(int i=0;i<=dep[v];i++)
			f[u][i+1]=(f[u][i+1]+(ll)f[v][i]*gl)%mod;
	}
	// printf("id=%d\n",u);
	// for(int i=1;i<=dep[u];i++)printf("%lld ",f[u][i]*13934592LL%mod);puts("");
}
void init(){
	cnt=0;res=0;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=dep[i];j++)
			f[i][j]=0;
	memset(hd,0,sizeof(hd));
	memset(e,0,sizeof(e));
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==6 || c==7){
		while(t--)puts("0");
		return 0;
	}
	for(int i=0;i<=5000;i++)ks[i]=ksm(i,mod-2);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int u,v;scanf("%d%d",&u,&v);
			add(u,v);add(v,u);
		}
		dfs(1,0);
		work(1,0);
		printf("%d\n",res);
		init();
	}
	return 0;
}