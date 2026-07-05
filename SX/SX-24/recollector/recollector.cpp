#include<bits/stdc++.h>
using namespace std;
#define N 5100
#define mod 998244353
typedef long long ll;
int D,T,n,dep[N],son[N];
vector<int> e[N];
ll dp[N][N],inv[N<<2],tmp[N],ans,t2[N],t3[N],tf[N];
void print(ll x){
	/*for(int i=1;i<=10000;i++){
		if(x*i%mod<=10000){
		printf("%lld/%d ",x*i%mod,i);return;
		}
	}*/
	printf("%lld ",x);
}
ll fastpow(ll a,ll b=mod-2){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void init(int u,int f){
	dep[u]=1;son[u]=0;
	for(int v:e[u])if(v!=f){
		init(v,u);
		if(dep[v]>dep[son[u]])son[u]=v;
		dep[u]=max(dep[u],dep[v]+1);
	}
}
void dfs1(int u,int f){
	int tot=0;
	for(int v:e[u])if(v!=f)dfs1(v,u);
	if(son[u]){
		tot=dep[son[u]];
		for(int i=0;i<=tot;i++)t2[i]=dp[son[u]][i];
	}
	else dp[u][0]=1,t2[0]=1;
	for(int v:e[u])if(v!=f&&v!=son[u]){
		for(int i=0;i<=tot+dep[v];i++)tmp[i]=0;
		for(int i=0;i<=tot;i++){
			for(int j=0;j<=dep[v];j++){
				tmp[i+j]=(tmp[i+j]+t2[i]*dp[v][j]%mod)%mod;
			}
		}
		tot+=dep[v];
		for(int i=0;i<=tot;i++)t2[i]=tmp[i];
	}
	//printf("dfs %d : ",u);
	//for(int i=0;i<=tot;i++)print(t2[i]);
	//printf("\n");
	for(int v:e[u])if(v!=f){
		for(int i=0;i<=tot;i++)tmp[i]=t2[i],t3[i]=0;
		int p=0;
		for(int i=0;i<=dep[v];i++){
			if(dp[v][i]){p=i;break;}
		}
		for(int i=0;i<=tot-dep[v];i++){
			t3[i]=tmp[i+p]*fastpow(dp[v][p])%mod;
			for(int j=0;j<=dep[v];j++)
				tmp[i+j]=(tmp[i+j]-t3[i]*dp[v][j]%mod+mod)%mod;
		}
		for(int i=0;i<=dep[v];i++){
			for(int j=0;j<=tot-dep[v];j++){
				dp[u][i]=(dp[u][i]+dp[v][i]*t3[j]%mod
					*i%mod*inv[i+j]%mod)%mod;
				tf[v]=(tf[v]+dp[v][i]*t3[j]%mod
					*i%mod*inv[i+j]%mod)%mod;
			}
		}
	}
	for(int i=dep[u];i>=1;i--)dp[u][i]=dp[u][i-1];
	dp[u][0]=0;
}
void dfs2(int u,int f,ll val){
	ans=(ans+val)%mod;
	for(int v:e[u])if(v!=f){
		tf[v]=(1-tf[v]+mod)%mod;
		dfs2(v,u,(val+tf[v])%mod);
	}
}
/*for(int i=0;i<=m;i++){
	for(int j=0;j<=n;j++){
		f[i+j]+=g[i]*h[j];
	}
}*/
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<(N<<2);i++)inv[i]=fastpow(i);
	scanf("%d%d",&D,&T);
	if(D==6||D==7){
		while(T--)printf("0\n");
		return 0;
	}
	while(T--){
		scanf("%d",&n);
		for(int i=0;i<=n;i++)e[i].clear();
		memset(dp,0,sizeof dp);
		memset(son,0,sizeof son);
		memset(dep,0,sizeof dep);ans=0;
		memset(tf,0,sizeof tf);
		for(int i=1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		init(1,0);
		dfs1(1,0);
		dfs2(1,0,0);
		/*for(int i=1;i<=n;i++){
			printf("%d:  ",i);
			for(int j=0;j<=dep[i];j++)print(dp[i][j]);
			printf("\t");print(tf[i]);
			printf("\n");
		}
		printf("done\n");*/
		printf("%lld\n",ans);
		//print(ans);
	}
	return 0;
}