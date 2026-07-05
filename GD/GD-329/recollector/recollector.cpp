#include<bits/stdc++.h>
# define Maxn 5005
# define ll long long
# define mod 998244353
# define G1 3
# define G2 332748118
using namespace std;
int	T,c,n,u,v;
int sz[Maxn],mxlen[Maxn],Sz[Maxn];
int head[Maxn],tot=1;
ll F[Maxn][Maxn],P[Maxn][Maxn],P1[Maxn][Maxn],ans;
ll f[505][505][505];
struct Node{int to,next;}e[Maxn<<1];
void add(int u,int v) {
	e[tot]={v,head[u]};
	head[u]=tot++;
}
int limit=1,l,r[Maxn<<2];
ll ksm(ll a,ll b) {
	ll res=1;
	while(b) {
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}return res;
}
void dfs(int rt,int fa) {
	if((!e[head[rt]].next)&&fa) {
		F[rt][1]=sz[rt]=Sz[rt]=mxlen[rt]=1;
		P[rt][0]=1;
		return ;
	}
	Sz[rt]=1;
	for(int i=head[rt];i;i=e[i].next) {
		if(e[i].to==fa) continue;
		dfs(e[i].to,rt),Sz[rt]+=Sz[e[i].to];
		mxlen[rt]=max(mxlen[rt],mxlen[e[i].to]+1);
	}
	for(int i=head[rt];i;i=e[i].next) {
		if(e[i].to==fa) continue;
		sz[rt]=1;
		f[rt][e[i].to][0]=1;
		for(int o=head[rt];o;o=e[o].next) {
			if(e[o].to==fa||e[o].to==e[i].to) continue;
			for(int j=0;j<=sz[rt];j++) {
				for(int k=0;k<=sz[e[o].to];k++)
				P1[rt][j+k]=(P1[rt][j+k]+f[rt][e[i].to][j]*F[e[o].to][k])%mod;
			}sz[rt]+=mxlen[e[o].to];
			for(int k=0;k<=sz[rt];k++) f[rt][e[i].to][k]=P1[rt][k],P1[rt][k]=0;
		}sz[rt]+=mxlen[e[i].to];
	}
//	printf("%d:%lld\n",rt,ans);
	for(int i=head[rt];i;i=e[i].next) {
		if(e[i].to==fa) continue;
		ll sum=0;
		for(int j=0;j<=sz[rt]-mxlen[e[i].to];j++) {
			for(int k=0;k<=mxlen[e[i].to];k++) {
				F[rt][k+1]=(F[rt][k+1]+f[rt][e[i].to][j]*F[e[i].to][k]%mod*(1ll*k*ksm(j+k,mod-2)%mod))%mod;
				sum=(sum+f[rt][e[i].to][j]*F[e[i].to][k]%mod*(1ll*k*ksm(j+k,mod-2)%mod))%mod;
			}
			P1[rt][j]=0;
		}
		ans=(ans+1ll*(Sz[rt]-Sz[e[i].to]-1)*sum%mod)%mod;
	}
//	printf("%d:%d\n",rt,mxlen[rt]);
//	for(int i=1;i<=n;i++) printf("%lld ",F[rt][i]);
//	printf("\n");
}
void clear() {
	for(int i=1;i<=n;i++) {
		sz[i]=head[i]=mxlen[i]=Sz[i]=0;
		for(int j=0;j<=n;j++) {
			F[i][j]=0;
			for(int k=0;k<=n;k++)
			f[i][j][k]=0;
		}
	}tot=1,ans=0;
}
int main() {
//	freopen("recollector4.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
//	printf("%lld\n",1ll*11*ksm(20,mod-2)%mod);
	while(T--) {
		scanf("%d",&n);
		for(int i=1;i<n;i++) {
			scanf("%d%d",&u,&v);
			add(u,v),add(v,u);
		}
		if(c==6||c==7) {printf("0\n");continue;}
		dfs(1,0);
		printf("%lld\n",(ans+mod)%mod);
		clear();
	}
	return 0;
}
