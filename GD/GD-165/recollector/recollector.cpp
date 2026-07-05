#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
#define ll long long
const int N=5010;
const ll M=998244353;
int C,T,n,i,idx,head[N],to[N<<1],nxt[N<<1],u,v,siz[N],trsiz[N],hson[N];
ll dp[N][N],tempdp[2][N],rev[N],ans;
void add(int u,int v){
	to[++idx]=v,nxt[idx]=head[u],head[u]=idx;
}
ll mi(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=ans*a%M;
		a=a*a%M;
		b>>=1;
	}
	return ans;
}
void dfs(int u,int f){
	int v,sumsiz=0,i,j,k,lim,curans=0;
	ll curadd,temp,revlimdp;
	bool hasson=0;
	siz[u]=trsiz[u]=1;
	for(i=head[u];i;i=nxt[i]){
		v=to[i];
		if(v==f) continue;
		dfs(v,u);
		hasson=1;
		trsiz[u]+=trsiz[v];
		siz[u]=max(siz[u],siz[v]+1);
		if(siz[hson[u]]<siz[v]) hson[u]=v;
	}
	if(!hasson){
		dp[u][1]=1;
		return;
	}
	tempdp[0][0]=1;
	for(i=head[u];i;i=nxt[i]){
		v=to[i];
		if(v==f||v==hson[u]) continue;
		for(k=1;k<=siz[v];++k) tempdp[0][sumsiz+k]=0;
		for(j=sumsiz;j>=0;--j){
			if(tempdp[0][j]==0) continue;
			for(k=siz[v];k>=1;--k) tempdp[0][j+k]=(tempdp[0][j+k]+tempdp[0][j]*dp[v][k]%M)%M;
			tempdp[0][j]=0;
		}
		sumsiz+=siz[v];
	}
	v=hson[u],curans=0;
	for(k=1;k<=siz[v];++k) tempdp[0][sumsiz+k]=0;
	for(j=sumsiz;j>=0;--j){
		if(tempdp[0][j]==0) continue;
		for(k=siz[v];k>=1;--k){
			curadd=tempdp[0][j]*dp[v][k]%M;
			tempdp[0][j+k]=(tempdp[0][j+k]+curadd)%M;
			curans=(curans+curadd*k%M*rev[j+k]%M)%M;
			dp[u][k+1]=(dp[u][k+1]+curadd*k%M*rev[j+k]%M)%M;
		}
		tempdp[0][j]=0;
	}
	ans=(ans+(1-curans+M)%M*trsiz[v]%M)%M;
	sumsiz+=siz[v];
	for(i=head[u];i;i=nxt[i]){
		v=to[i];
		if(v==f||v==hson[u]) continue;
		lim=1;
		while(dp[v][lim]==0) ++lim;
		revlimdp=mi(dp[v][lim],M-2);
		curans=0;
		for(j=lim;j<=sumsiz;++j){
			temp=tempdp[0][j];
			for(k=min(j,siz[v]);k>=lim+1;--k){
				curadd=tempdp[1][j-k]*dp[v][k]%M;
				temp=(temp-curadd+M)%M;
				curans=(curans+curadd*k%M*rev[j]%M)%M;
				dp[u][k+1]=(dp[u][k+1]+curadd*k%M*rev[j]%M)%M;
			}
			tempdp[1][j-lim]=temp*revlimdp%M;
			curadd=temp*lim%M*rev[j]%M;
			curans=(curans+curadd)%M;
			dp[u][lim+1]=(dp[u][lim+1]+curadd)%M;
		}
		ans=(ans+(1-curans+M)%M*trsiz[v]%M)%M;//ans∫ÛÀ„ 
	}
	
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&C,&T);
	for(i=1;i<=N-1;++i) rev[i]=mi(i,M-2);
	while(T--){
		memset(dp,0,sizeof(dp));
		memset(hson,0,sizeof(hson));
		scanf("%d",&n);
		memset(head,0,sizeof(head));
		idx=ans=0;
		for(i=1;i<n;++i){
			scanf("%d%d",&u,&v);
			add(u,v),add(v,u);
		}
		dfs(1,0);
		printf("%lld\n",ans);
		/*for(i=1;i<=n;++i){
			for(int j=1;j<=n;++j) cout<<dp[i][j]<<' ';
			cout<<"\n";
		}*/
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
