#include <cstdio>
#include <iostream>
using namespace std;
const int N=5005,PIN=1061109567,mod=998244353;
int n,ans=0,dmax[N],dmin[N],son[N],f[N][N],g1[N],g2[N],inv[N];
int len_list=0,e[N*2],ne[N*2],h[N];
int qpow(int a,int b){
	int ans=1;
	while(b>0){
		if(b&1) ans=1ll*ans*a%mod;
		a=1ll*a*a%mod; b>>=1;
	}
	return ans;
}
void add_once(int a,int b){
	e[len_list]=b;
	ne[len_list]=h[a];
	h[a]=len_list++;
}
void add_twice(int a,int b){
	add_once(a,b);
	add_once(b,a);
}
void dfs1(int u,int fa){
	son[u]=1;
	for(int i=h[u];i>=0;i=ne[i]){
		if(e[i]==fa) continue;
		dfs1(e[i],u),son[u]+=son[e[i]];
	}
}
void dfs2(int u,int fa){
	int i,j,k,pl=0,pr=0,spl,spr,s1,s2;
	dmax[u]=1,dmin[u]=(son[u]==1)?1:PIN;
	for(i=0;i<=n;i++) f[u][i]=0;
	if(son[u]==1){ f[u][1]=1; return ; }
	for(i=h[u];i>=0;i=ne[i]){
		if(e[i]==fa) continue; else dfs2(e[i],u);
		dmax[u]=max(dmax[u],dmax[e[i]]+1);
		dmin[u]=min(dmin[u],dmin[e[i]]+1);
	}
	for(i=0;i<=n;i++) g1[i]=!i,g2[i]=0;
	for(i=h[u];i>=0;i=ne[i]){
		if(e[i]==fa) continue;
		for(j=pr;j>=pl;j--){
			for(k=dmin[e[i]];k<=dmax[e[i]];k++)
				g1[j+k]=(g1[j+k]+1ll*g1[j]*f[e[i]][k])%mod;
			g1[j]=0;
		}
		pl+=dmin[e[i]],pr+=dmax[e[i]];
	}
	for(i=h[u];i>=0;i=ne[i]){
		if(e[i]==fa) continue;
		spl=pl-dmin[e[i]],spr=pr-dmax[e[i]],s2=1;
		s1=qpow(f[e[i]][dmin[e[i]]],mod-2);
		for(j=pl;j<=pr;j++) g2[j]=g1[j];
		for(j=spl;j<=spr;j++){
			g2[j]=1ll*g2[j+dmin[e[i]]]*s1%mod,g2[j+dmin[e[i]]]=0;
			for(k=dmax[e[i]];k>dmin[e[i]];k--)
				g2[j+k]=(g2[j+k]-1ll*g2[j]*f[e[i]][k]%mod+mod)%mod;
		}
		for(j=spl;j<=spr;j++)
			for(k=dmin[e[i]];k<=dmax[e[i]];k++){
				s1=1ll*k*inv[j+k]%mod*g2[j]%mod*f[e[i]][k]%mod;
				f[u][k+1]=(f[u][k+1]+s1)%mod,s2=(s2-s1+mod)%mod;
			}
		ans=(ans+1ll*s2*son[e[i]])%mod;
		for(j=spl;j<=spr;j++) g2[j]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int i,t,x,y;
	for(scanf("%*d%d",&t);t>0;t--){
		scanf("%d",&n),len_list=0;
		for(i=1;i<=n;i++) h[i]=-1;
		for(i=1;i< n;i++) scanf("%d%d",&x,&y),add_twice(x,y);
		for(i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
		ans=0,dfs1(1,0),dfs2(1,0);
		printf("%d\n",ans);
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}