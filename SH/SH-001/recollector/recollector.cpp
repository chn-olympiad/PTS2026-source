#include <bits/stdc++.h>
#define MOD 998244353
inline int pw(int a,int b) {
	int as=1;
	while(b) {
		if(b&1) as=1ll*as*a%MOD;
		a=1ll*a*a%MOD;b>>=1;
	}
	return as;
}
inline int ni(int a) {
	return pw(a,MOD-2);
}
int C,T,N,hd[5009],to[10009],nxt[10009],k,siz[5009],iv[5009],sz,siz2[5009];
void l(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
int dp[5009][5009],tq[5009],tq2[5009],ans;
void jr(int x) {
	for(int i=0;i<=sz+siz[x];i++) tq2[i]=0;
	for(int i=sz;i>=0;i--) {
		if(tq[i]==0) continue;
		for(int j=1;j<=siz[x];j++) {
			tq2[i+j]=(tq2[i+j]+1ll*tq[i]*dp[x][j])%MOD;
		}
	}	
	sz+=siz[x];
	for(int i=0;i<=sz;i++) tq[i]=tq2[i];
}
void cx(int x) {
	int lb=1;
	while(dp[x][lb]==0) lb++;
	int aq=ni(dp[x][lb]);
	for(int i=0;i<=sz-siz[x];i++) {
		tq2[i]=1ll*tq[i+lb]*aq%MOD;
		if(tq2[i]==0) continue;
		for(int j=1;j<=siz[x];j++) {
			tq[i+j]=(tq[i+j]+1ll*(MOD-tq2[i])*dp[x][j])%MOD;
		}
	}
	sz-=siz[x];
	for(int i=0;i<=sz;i++) tq[i]=tq2[i];
}
void dfs(int n,int f) {
	int dg=0;
	siz[n]=1;
	siz2[n]=1;
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		dfs(to[i],n);
//		siz[n]+=siz[to[i]];
		siz[n]=std::max(siz[n],siz[to[i]]+1);
		siz2[n]+=siz2[to[i]];
		dg++;
	}
	memset(dp[n],0,sizeof(dp[n]));
	if(dg==0) {
		dp[n][1]=1;
		return;
	}
	sz=0;
	tq[0]=1;
	for(int j=hd[n];j;j=nxt[j]) {
		if(to[j]!=f) jr(to[j]);
	}
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		cx(to[i]);
		for(int j=0;j<=sz;j++) {
			if(tq[j]==0) continue;
			for(int k=1;k<=siz[to[i]];k++) {
				int tc=1ll*tq[j]*dp[to[i]][k]%MOD;
				if(tc==0) continue;
				int xx=1ll*k*iv[k+j]%MOD;
				tc=1ll*xx*tc%MOD;
				ans=(ans+1ll*tc*(siz2[n]-siz2[to[i]]-1))%MOD;
				dp[n][k+1]=(dp[n][k+1]+tc)%MOD;
			}
		}
		jr(to[i]);
	}
}
signed main(void) {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d %d",&C,&T);
	while(T--) {
		scanf("%d",&N);
		for(int i=1;i<=N;i++) hd[i]=0,iv[i]=ni(i);k=0;
		for(int i=1;i<N;i++) {
			int u,v;
			scanf("%d %d",&u,&v);
			l(u,v),l(v,u);
		}
		ans=0;
		dfs(1,0);
		printf("%d\n",ans);
	}
}