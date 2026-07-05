#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
inline int poW(int x,int y=mod-2){
	int res=1;
	while(y){
		if(y&1) res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int C,t;
int invn[5005];
int n;
vector<int> g[5005];
int md[5005];
int dp[5005][5005];
int f[5005];
int tmp[5005];
int pf[5005];
int ans;
void clear(){
	for(int i=0;i<=n;++i){
		ans=0;
		md[i]=f[i]=tmp[i]=pf[i]=0;
		g[i].clear();
		for(int j=0;j<=n;++j) dp[i][j]=0;
	}
}
void MUL(int* F,int* G,int NF,int NG){
	int N=NF+NG;
	for(int i=0;i<=N;++i) tmp[i]=0;
	for(int i=0;i<=NF;++i)
		for(int j=0;j<=NG;++j){
			(tmp[i+j]+=F[i]*G[j])%=mod;
		}
	for(int i=0;i<=N;++i) F[i]=tmp[i];
}
void DIV(int* F,int* G,int NF,int NG){
	int N=NF-NG;
	for(int i=0;i<=N;++i) tmp[i]=0;
	int dv=poW(G[NG],mod-2);
	for(int i=N;~i;--i){
		int cur=F[i+NG]*dv%mod;
		tmp[i]=cur;
		for(int j=0;j<=NG;++j){
			F[i+j]=F[i+j]-cur*G[j]%mod;
			if(F[i+j]<0) F[i+j]+=mod;
		}
	}
	for(int i=0;i<=N;++i) F[i]=tmp[i];
}
void dfs1(int v,int fa){
	md[v]=1;
	int smd=0;
	for(auto to:g[v])if(to!=fa){
		dfs1(to,v);
		md[v]=max(md[v],md[to]+1);
		smd+=md[to];
	}
	if(!smd){
		dp[v][1]=1;
		return;
	}
	for(int i=0;i<=smd;++i) f[i]=0;
	smd=0;
	f[0]=1;
	for(auto to:g[v])if(to!=fa){
		MUL(f,dp[to],smd,md[to]);
		smd+=md[to];
	}
	for(auto to:g[v])if(to!=fa){
		DIV(f,dp[to],smd,md[to]);
		smd-=md[to];
		for(int i=1;i<=md[to];++i){
			for(int j=0;j<=smd;++j){
				int p=i*invn[i+j]%mod;
				p=dp[to][i]*f[j]%mod*p%mod;
				dp[v][i+1]+=p;
				pf[to]+=p;
				if(dp[v][i+1]>=mod) dp[v][i+1]-=mod;
				if(pf[to]>=mod) pf[to]-=mod;
			}
		}
		MUL(f,dp[to],smd,md[to]);
		smd+=md[to];
	}
	// cerr<<"dp["<<v<<"]:\n";
	// for(int i=1;i<=md[v];++i){
	// 	cerr<<dp[v][i]<<" ";
	// }
	// cerr<<"\n";
}
void dfs2(int v,int fa){
	if(v!=1){
		pf[v]=(1-pf[v]+mod)%mod;
		pf[v]=(pf[v]+pf[fa])%mod;
		ans=(ans+pf[v])%mod;
	}
	for(auto to:g[v])if(to!=fa) dfs2(to,v);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;++i) invn[i]=poW(i,mod-2);
	scanf("%lld%lld",&C,&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1,x,y;i<n;++i){
			scanf("%lld%lld",&x,&y);
			g[x].push_back(y);
			g[y].push_back(x);
		}
		dfs1(1,0);
		dfs2(1,0);
		printf("%lld\n",ans);
		clear();
	}
	return 0;
}