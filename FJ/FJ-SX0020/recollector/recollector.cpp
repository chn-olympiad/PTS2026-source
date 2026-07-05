#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
inline int add(int x,int y){
	return x+y>=mod?x+y-mod:x+y;
}
inline int del(int x,int y){
	return x-y<0?x-y+mod:x-y;
}
inline int mypow(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=1ll*ans*x%mod;
		y>>=1;
		x=1ll*x*x%mod;
	}
	return ans;
}
int c,T,n,head[N],to[N<<1],nex[N<<1],cnt,f[N][N],fa[N],maxd[N],mind[N],g[N],h[N],inv[N],F[N];
inline void addedge(int x,int y){
	to[++cnt]=y,nex[cnt]=head[x],head[x]=cnt;
}
inline void dfs(int x){
	int MAX=0,MIN=0;
	maxd[x]=1,mind[x]=1e9;
	f[x][0]=1;
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa[x])continue;
		fa[y]=x;
		dfs(y);
		maxd[x]=max(maxd[x],maxd[y]+1);
		mind[x]=min(mind[x],mind[y]+1);
		for(int j=MIN+mind[y];j<=MAX+maxd[y];++j)g[j]=0;
		for(int j=MIN;j<=MAX;++j){
			for(int k=mind[y];k<=maxd[y];++k){
				g[j+k]=add(g[j+k],1ll*f[x][j]*f[y][k]%mod);
			}
		}
		MAX+=maxd[y],MIN+=mind[y];
		for(int j=MIN;j<=MAX;++j)f[x][j]=g[j];
	}
	if(!MAX){
		f[x][1]=1;
		mind[x]=1;
	}
	else{
		for(int i=mind[x];i<=maxd[x];++i)F[i]=0;
		for(int i=head[x];i;i=nex[i]){
			int y=to[i];
			if(y==fa[x])continue;
			int iv=mypow(f[y][mind[y]],mod-2);
			for(int j=MIN;j<=MAX-maxd[y]+mind[y];++j){
				g[j-mind[y]]=f[x][j];
				for(int k=mind[y]+1;k<=maxd[y]&&j-k>=MIN-mind[y];++k){
					g[j-mind[y]]=del(g[j-mind[y]],1ll*f[y][k]*g[j-k]%mod);
				}
				g[j-mind[y]]=1ll*g[j-mind[y]]*iv%mod;
			}
			h[y]=1;
			for(int j=mind[y];j<=maxd[y];++j){
				for(int k=MIN-mind[y];k<=MAX-maxd[y];++k){
					int v=1ll*f[y][j]*g[k]%mod*j%mod*inv[j+k]%mod;
					h[y]=del(h[y],v);
					F[j+1]=add(F[j+1],v);
				}
			}
		}
		for(int i=mind[x];i<=maxd[x];++i)f[x][i]=F[i];
	}
}
inline void dfs2(int x){
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y!=fa[x]){
			h[y]=add(h[y],h[x]);
			dfs2(y);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1;
	for(int i=2;i<N;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d",&n);
		cnt=0;
		for(int i=1;i<=n;++i)head[i]=h[i]=0;
		int x,y;
		for(int i=1;i<n;++i){
			scanf("%d%d",&x,&y);
			addedge(x,y),addedge(y,x);
		}
		dfs(1);
		dfs2(1);
		int ans=0;
		for(int i=1;i<=n;++i)ans=add(ans,h[i]);
		printf("%d\n",ans);
	}
}
