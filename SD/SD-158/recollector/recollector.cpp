#include<bits/stdc++.h>
using namespace std;
const int p=998244353;
int hd[5010],inv[5010];
struct noden
{
	int t,nx;
}edg[10010];
int lenn[5010],lenm[5010],sz[5010];
int tmp[5010];
int f[5010][5010],fni[5010];
int ans[5010];
int ksm(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=1LL*ans*a%p;
		a=1LL*a*a%p;b>>=1;
	}
	return ans;
}
void dfs(int u,int ff)
{
	int i,j,k,v,vl,sn=0,sm=0;
	sz[u]=1;
	for(i=hd[u];~i;i=edg[i].nx)
	{
		v=edg[i].t;
		if(v==ff) continue;
		dfs(v,u);sz[u]+=sz[v];
		lenn[u]=max(lenn[u],lenn[v]+1);
		lenm[u]=min(lenm[u],lenm[v]+1);
	}
	tmp[0]=1;
	for(i=hd[u];~i;i=edg[i].nx)
	{
		v=edg[i].t;
		if(v==ff) continue;
		for(j=sn+lenn[v];j>=sm+lenm[v];--j)
		{
			tmp[j]=0;
			for(k=max(lenm[v],j-sn);k<=min(j-sm,lenn[v]);++k)
				tmp[j]=(tmp[j]+1LL*tmp[j-k]*f[v][k]%p)%p;
		}
		for(;j>=sm;--j) tmp[j]=0;
		sn+=lenn[v];sm+=lenm[v];
	}
	if(lenn[u]==1)
	{
		f[u][1]=lenm[u]=fni[u]=1;
		return;
	}
	for(i=hd[u];~i;i=edg[i].nx)
	{
		v=edg[i].t;
		if(v==ff) continue;
		sn-=lenn[v];sm-=lenm[v];
		for(j=sm;j<=sn;++j)
		{
			tmp[j]=1LL*tmp[j+lenm[v]]*fni[v]%p;
			for(k=lenm[v];k<=lenn[v];++k)
				tmp[j+k]=(tmp[j+k]+p-1LL*tmp[j]*f[v][k]%p)%p;
		}
		for(j=lenm[v];j<=lenn[v];++j)
			for(k=sm;k<=sn;++k)
			{
				vl=1LL*tmp[k]*f[v][j]%p*j%p*inv[j+k]%p;
				ans[v]=(ans[v]+vl)%p;f[u][j+1]=(f[u][j+1]+vl)%p;
			}
		for(j=sn+lenn[v];j>=sm+lenm[v];--j)
		{
			tmp[j]=0;
			for(k=max(lenm[v],j-sn);k<=min(j-sm,lenn[v]);++k)
				tmp[j]=(tmp[j]+1LL*tmp[j-k]*f[v][k]%p)%p;
		}
		for(;j>=sm;--j) tmp[j]=0;
		sn+=lenn[v];sm+=lenm[v];
	}
	fni[u]=ksm(f[u][lenm[u]],p-2);
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int i,j,cases,tt,n,x,y,ams;
	inv[0]=inv[1]=1;
	for(i=2;i<=5000;++i) inv[i]=1LL*(p-p/i)*inv[p%i]%p;
	scanf("%d%d",&cases,&tt);
	while(tt--)
	{
		scanf("%d",&n);ams=0;
		for(i=1;i<=n;++i)
		{
			hd[i]=-1;ans[i]=sz[i]=0;
			lenn[i]=1;lenm[i]=1e9;
			for(j=1;j<=n;++j) f[i][j]=0;
		}
		for(i=1;i<=n-1;++i)
		{
			scanf("%d%d",&x,&y);
			edg[i].t=y;
			edg[i].nx=hd[x];
			hd[x]=i;
			edg[i+n].t=x;
			edg[i+n].nx=hd[y];
			hd[y]=i+n;
		}
		dfs(1,0);
		for(i=2;i<=n;++i) ams=(ams+1LL*(1+p-ans[i])*sz[i]%p)%p;
		printf("%d\n",ams);
	}
	return 0;
}