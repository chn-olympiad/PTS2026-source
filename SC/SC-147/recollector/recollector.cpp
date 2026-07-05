#include <bits/stdc++.h>

using namespace std;

const int N=5e3+10,Mod=998244353;
long long c,t,n,x,y,f[N][N],kj[N],inv[N],sz[N],res,pre[N][N],ls[N][N],dep[N],smdep[N];
vector <int > v[N];

long long pw(long long a,long long b)
{
	long long res=1;
	while(b)
	{
		if(b&1) res=res*a%Mod;
		a=a*a%Mod;
		b>>=1;
	} 
	return res;
}

void dfs(int nw,int fa) 
{
	sz[nw]++;
	int tot=0,flag=0,son=0,son2=0,sn=0;
	for(int go:v[nw]) if(go!=fa) 
	{
		dfs(go,nw);
		sz[nw]+=sz[go];
		son2++,sn=go;
		flag=1;
		smdep[nw]+=dep[go];
		dep[nw]=max(dep[nw],dep[go]+1);
	}
	if(flag==0) 
	{
		f[nw][1]=1,dep[nw]=1;
		return ;
	}
	if(son2==1) 
	{
		for(int i=1;i<=dep[sn];i++) f[nw][i+1]=f[sn][i];
		return ;
	}
	int pr=0;
	pre[0][0]=1;
	for(int go:v[nw]) if(go!=fa)
	{
		son++;
		++tot;
		for(int k=0;k<=dep[go];k++) if(f[go][k])
		{
			for(int j=0;j<=pr;j++) 
			{
				pre[tot][j+k]=(pre[tot-1][j]*f[go][k]+pre[tot][j+k])%Mod;
			}
		}
		pr+=dep[go];
	}
	ls[tot+1][0]=1;
	pr=0;
	for(int i=(int)v[nw].size()-1;i>=0;i--) 
	{
		int go=v[nw][i];
		if(go!=fa) 
		{
			for(int k=0;k<=dep[go];k++) if(f[go][k]) 
			{
				for(int j=0;j<=pr;j++)
				{
					ls[tot][j+k]=(ls[tot+1][j]*f[go][k]+ls[tot][j+k])%Mod;
				}
			}
			pr+=dep[go];
			tot--; 
		}
	}
	tot=0;
	for(int go:v[nw]) if(go!=fa) 
	{
		tot++;
		for(int j=0;j<=smdep[nw];j++) kj[j]=0;
		for(int j=0;j<=smdep[nw];j++) if(pre[tot-1][j])
		{
			for(int k=0;j+k<=smdep[nw];k++) kj[j+k]=(kj[j+k]+1ll*pre[tot-1][j]*ls[tot+1][k])%Mod; 
		}
		long long gl=0;
		for(int k=0;k<=dep[go];k++) if(f[go][k]) 
		{
			for(int j=0;j<=smdep[nw];j++) 
			{
				gl=(gl+1ll*kj[j]*f[go][k]%Mod*k%Mod*inv[k+j])%Mod;
				f[nw][k+1]=(f[nw][k+1]+1ll*kj[j]*f[go][k]%Mod*k%Mod*inv[k+j])%Mod;
			}
		}
		res=(res+(1-gl+Mod)*sz[go])%Mod;
	}
	for(int i=0;i<=son+1;i++)
	{
		for(int j=0;j<=smdep[nw];j++) pre[i][j]=ls[i][j]=0;
	}
	return ;
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	for(int i=1;i<=N-5;i++) inv[i]=pw(i,Mod-2);
	while(t--) 
	{
		scanf("%lld",&n);
		res=0;
		for(int i=1;i<n;i++) 
		{
			scanf("%lld%lld",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,1);
		printf("%lld\n",res);
		for(int i=0;i<=n;i++) 
		{
			v[i].clear();
			sz[i]=dep[i]=smdep[i]=0;
			for(int j=0;j<=n+1;j++) f[i][j]=0;
		}
	}
	return 0;
} 