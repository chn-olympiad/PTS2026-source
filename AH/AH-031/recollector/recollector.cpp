#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int c,t,n,x,y;
struct edge{
	int next,to;
}kc[10005];
int head[5005],num;
void add_edge(int o,int p){
	kc[++num].next=head[o];
	kc[num].to=p;
	head[o]=num;
}
long long inv[5005];
long long fastpow(long long o,long long p){
	if(p==0) return 1;
	long long ss=fastpow(o,p/2);
	if(p&1ll) return ss*ss%mod*o%mod;
	else return ss*ss%mod;
}
long long ans,dp[5005][5005];
int sd[5005],sz[5005],usf[5005][5005],len[5005],son[5005];
long long wk[5005][5005],wk2[5005][5005],op[5005];
int us1[5005],us2[5005];
void dfs(int f,int u){
	int sum=0,l=0;
	sd[u]=1;sz[u]=1;
	for(int i=head[u];i;i=kc[i].next){
		if(kc[i].to==f) continue;
		dfs(u,kc[i].to);
		sd[u]=max(sd[u],sd[kc[i].to]+1);
		sz[u]+=sz[kc[i].to];
		sum+=sd[kc[i].to];
	}
	for(int i=head[u];i;i=kc[i].next){
		if(kc[i].to==f) continue;
		son[++l]=kc[i].to;	
	}
	if(l==0){
		dp[u][1]=1;
	}else{
		for(int i=1;i<=sum;i++) wk[0][i]=0;
		wk[0][0]=1;
		for(int i=1;i<=l;i++){
			for(int j=1;j<=sum;j++) wk[i][j]=0;
			for(int j=1;j<=len[son[i]];j++){
				for(int k=usf[son[i]][j];k<=sum;k++){
					wk[i][k]=wk[i][k]+wk[i-1][k-usf[son[i]][j]]*dp[son[i]][usf[son[i]][j]]%mod;
					if(wk[i][k]>=mod) wk[i][k]-=mod;
				}
			}
		}
		for(int i=1;i<=sum;i++) wk2[l+1][i]=0;
		wk2[l+1][0]=1;
		for(int i=l;i>=1;i--){
			for(int j=0;j<=sum;j++) wk2[i][j]=0;
			for(int j=1;j<=len[son[i]];j++){
				for(int k=usf[son[i]][j];k<=sum;k++){
					wk2[i][k]=wk2[i][k]+wk2[i+1][k-usf[son[i]][j]]*dp[son[i]][usf[son[i]][j]]%mod;
					if(wk2[i][k]>=mod) wk2[i][k]-=mod;
				}
			}
		}
		int sum1=0;
		for(int i=1;i<=l;i++){
			for(int j=0;j<=sum-sd[son[i]];j++) op[j]=0;
			int l1=0,l2=0;
			for(int j=0;j<=sum1;j++){
				if(wk[i-1][j]!=0){
					us1[++l1]=j;
				}
			}
			for(int j=0;j<=sum-sum1-sd[son[i]];j++){
				if(wk2[i+1][j]!=0){
					us2[++l2]=j;
				}
			}
			for(int j=1;j<=l1;j++){
				for(int k=1;k<=l2;k++){
					op[us1[j]+us2[k]]=op[us1[j]+us2[k]]+wk[i-1][us1[j]]*wk2[i+1][us2[k]]%mod;
					if(op[us1[j]+us2[k]]>=mod) op[us1[j]+us2[k]]-=mod;
				}
			}
			for(int j=1;j<=len[son[i]];j++){
				for(int k=0;k<=sum-sd[son[i]];k++){
					long long p=dp[son[i]][usf[son[i]][j]]*op[k]%mod*usf[son[i]][j]%mod*inv[k+usf[son[i]][j]]%mod;
					dp[u][usf[son[i]][j]+1]=dp[u][usf[son[i]][j]+1]+p;
					if(dp[u][usf[son[i]][j]+1]>=mod) dp[u][usf[son[i]][j]+1]-=mod;
					ans=ans+p*((1ll)*(sz[u]-sz[son[i]]-1))%mod;
					if(ans>=mod) ans-=mod;	
				}
			}
			sum1+=sd[son[i]];
		}
	}
	for(int i=1;i<=sd[u];i++){
		if(dp[u][i]!=0){
			usf[u][++len[u]]=i;
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	for(int i=1;i<=5000;i++){
		inv[i]=fastpow(i,mod-2);
	}
	while(t--){
		scanf("%d",&n);
		memset(head,0,sizeof(head));
		num=0;
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
			add_edge(x,y);
			add_edge(y,x);
		}
		ans=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n;j++){
				dp[i][j]=0;
			}
			len[i]=0;
		}
		dfs(0,1);
		printf("%lld\n",ans);
	}
	return 0;
}
//just do your best
