#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t,ecnt;
struct edge{
	int to,nextt;
}e[10010];
int fir[5010],p[5010],siz[5010],dep[5010],far[5010];
int dp[5010][5010],g[5010][5010];
int s[5010][5010],sg[5010][5010];
void add(int u,int v){
	e[++ecnt].to=v,e[ecnt].nextt=fir[u],fir[u]=ecnt;
}
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1)res*=x,res%=mod;
		x*=x,x%=mod;
		y>>=1;
	}
	return res;
}
int n;
void dfs(int u,int fa){
	dep[u]=dep[fa]+1,far[u]=1,siz[u]=1;
	for(int i=0;i<=dep[u];i++)
		dp[u][i]=0;
	int ctn=0;
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==fa)continue;
		dfs(v,u);
		far[u]=max(far[v]+1,far[u]);
		siz[u]+=siz[v];ctn++;
	}
	for(int i=0;i<=far[u];i++)
		g[u][i]=0;
	for(int j=0;j<=ctn;j++){
		for(int i=1;i<=siz[u];i++)
			s[j][i]=sg[j][i]=0;
		s[j][0]=1;
	}
	int tot=0,cnt=0;
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==fa)continue;
//		printf("%lld now should without %lld ,with",u,cnt+1);
		for(int o=1;o<=ctn;o++){
			if(cnt+1==o)continue;
//			printf("%lld ",o);
			for(int l=cnt-(o<=cnt);l<=tot;l++)
				for(int j=1;j<=siz[v];j++){
					sg[o][l+j]+=s[o][l]*g[v][j]%mod,sg[o][l+j]%=mod;
//					if(o==2&&l==0&&j==1)printf("@@@@@ %lld %lld %lld",);
				}
		}
//		printf("\n");
		tot+=siz[v],cnt++;
//		printf("%lld de %lld th son %lld\n",u,cnt,v);
		for(int o=1;o<=ctn;o++){
			if(o==cnt)continue;
			for(int j=1;j<=tot;j++)
				s[o][j]=sg[o][j],sg[o][j]=0;
		}
	}
	
//	printf("s array of %lld\n",u);
//	for(int o=1;o<=ctn;o++)
//		for(int j=ctn-1;j<=tot;j++)
//			printf("without %lld , sum=%lld , %lld\n",o,j,s[o][j]);
	cnt=0;
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==fa)continue;
		cnt++;
		for(int j=ctn-1;j<=tot-siz[v];j++)
			for(int l=1;l<=siz[v];l++){
				p[v]+=g[v][l]*s[cnt][j]%mod*l%mod*qpow((j+l)%mod,mod-2)%mod,p[v]%=mod;
			}
		for(int j=1;j<=far[v];j++)
			g[u][j+1]+=p[v]*g[v][j]%mod,g[u][j+1]%=mod;
//		p[v]=l[v]*qpow(sum,mod-2)%mod;
//		l[u]+=p[v]*(l[v]+1)%mod,l[u]%=mod;
	}
	if(cnt==0)g[u][1]=1;
//	printf("g array of %lld:\n",u);
//	for(int j=1;j<=far[u];j++)
//		printf("%lld ",g[u][j]);
//	printf("\n");
//	printf("%lld %lld %lld %lld\n",u,fa,p[u],l[u]);
}
void solve(int u,int fa){
//	printf("%lld %lld %lld\n",u,fa,dp[u][0]);
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==fa)continue;
		for(int j=0;j<dep[u];j++)
			dp[v][j]+=dp[u][j]*p[v]%mod,dp[v][j]%=mod,
			dp[v][j+1]+=dp[u][j]*(1+mod-p[v])%mod,dp[v][j+1]%=mod;
		solve(v,u);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
//	for(int i=1;i<=100;i++)
//		for(int j=1;j<=100;j++)
//			printf("%lld\\%lld=%lld\n",i,j,i*qpow(j,mod-2)%mod);
	while(t--){
		ecnt=0;
		memset(fir,0,sizeof(fir));
		memset(p,0,sizeof(p));
//		memset(l,0,sizeof(l));
//		memset(dp,0,sizeof(dp));
		scanf("%lld",&n);
		int flag=1;
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%lld%lld",&u,&v);
			add(u,v);
			add(v,u);
			if(u!=i||v!=i+1)flag=0;
		}
		if(flag){
			printf("0\n");
			continue;
		}
		p[1]=1;
		dfs(1,0);
//		printf("\n\n");
//		for(int i=1;i<=n;i++)
//			printf("%lld %lld\n",i,p[i]);
//		printf("\n\n");
		dp[1][0]=1;
		solve(1,0);
		int res=0;
		for(int i=1;i<=n;i++)
			for(int j=0;j<dep[i];j++){
//				printf("%lld %lld %lld\n",i,j,dp[i][j]);
				res+=dp[i][j]*j%mod,res%=mod;
			}
		printf("%lld\n",res);
	}
	return 0;
}

