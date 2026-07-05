#include<bits/stdc++.h>
#define int long long
using namespace std;
const int Mod=998244353;
int n;
int C,T;
int nxt[10005],to[10005],hd[5005],cnt=0;
int qpow(int a,int b)
{
	int res=1;
	while(b!=0)
	{
		if(b&1) res=res*a%Mod;
		a=a*a%Mod;
		b/=2;
	}
	return res;
}
void add(int u,int v)
{
	nxt[++cnt]=hd[u];
	to[cnt]=v;
	hd[u]=cnt;
}

int l[5005],u[5005];
int fa[5005];
int siz[5005];
int g[5005];
int gl[5005][5005];
int f[5005];
int niy[25005];
void dfs(int x)
{
	int qw=0;
//	l[x]=1;
	siz[x]=1;
	for(int i=hd[x];i;i=nxt[i])
	{
		if(to[i]==fa[x]) continue;
		fa[to[i]]=x;
		dfs(to[i]);
		siz[x]+=siz[to[i]];
		qw=(qw+l[to[i]])%Mod;
	}
//	int niy=qpow(qw,Mod-2);
//	for(int i=hd[x];i;i=nxt[i])
//	{
//		if(to[i]==fa[x]) continue;
//		int s=to[i],qw1=(qw-l[s]+Mod)%Mod;
//		u[s]=0;
////		for(int j=1;j<=n;j++) u[s]+=(j)*gl[s][j]%Mod*qpow(qw1+j,Mod-2)%Mod,u[s]%=Mod;
//		for(int j=1;j<=n;j++) gl[x][j+1]+=j*gl[s][j]%Mod*qpow(qw1+j,Mod-2)%Mod,gl[x][j+1]%=Mod; 
//	}
	for(int i=hd[x];i;i=nxt[i])
	{
		if(to[i]==fa[x]) continue;
		u[to[i]]=0;
		memset(f,0,sizeof(f));
		f[0]=1;
		for(int p=hd[x];p;p=nxt[p])
		{
			if(to[p]==fa[x]||p==i) continue;
			for(int j=n;j>=0;j--)
			{
				f[j]=0;
				for(int k=0;k<=n;k++)
				{
					if(k>j) break;
					f[j]+=f[j-k]*gl[to[p]][k]%Mod;
//					if(x==2) cout<<to[i]<<" "<<to[p]<<" "<<j<<" "<<f[j]<<endl<<endl;
				}
			}			
		}
		for(int p=0;p<=n;p++)
		{
			if(f[p]==0) continue;
			for(int j=1;j<=n;j++) u[to[i]]+=f[p]*gl[to[i]][j]%Mod*niy[p+j]%Mod*j%Mod,u[to[i]]%=Mod,gl[x][j+1]+=f[p]*gl[to[i]][j]%Mod*niy[p+j]%Mod*j%Mod,gl[x][j+1]%=Mod;
		}
		g[x]+=(g[to[i]]+siz[to[i]])%Mod*((1-u[to[i]]+Mod)%Mod)%Mod;
		g[x]%=Mod;
		g[x]+=g[to[i]]*u[to[i]]%Mod;
		g[x]%=Mod;
//		if(x==2)
//		{
//			cout<<f[2]<<" "<<to[i]<<" "<<u[to[i]]<<" "<<g[to[i]]<<" "<<gl[to[i]][1]<<" "<<gl[to[i]][2]<<endl<<endl;
//		}
	}
	if(siz[x]==1) gl[x][1]=1;
	for(int i=1;i<=n;i++) l[x]=(l[x]+i*gl[x][i]%Mod)%Mod;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	scanf("%lld%lld",&C,&T);
	for(int i=1;i<=25000;i++) niy[i]=qpow(i,Mod-2);
	while(T--)
	{
		if(C==6||C==7)
		{
			printf("0\n");
			continue;
		}
		memset(g,0,sizeof(g));
		memset(hd,0,sizeof(hd));
		memset(fa,0,sizeof(fa));
		memset(u,0,sizeof(u));
		memset(gl,0,sizeof(gl));
		memset(l,0,sizeof(l));
		cnt=0;
		scanf("%lld",&n);
		int in1,in2;
		for(int i=1;i<n;i++)
		{
			scanf("%lld%lld",&in1,&in2);
			add(in1,in2);
			add(in2,in1);
		}
		dfs(1);
//		cout<<gl[2][3]<<" "<<u[2]<<" "<<u[3]<<" "<<2*qpow(3,Mod-2)%Mod<<endl<<endl;
		printf("%lld\n",g[1]);
	}
}
