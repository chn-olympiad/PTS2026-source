#include<bits/stdc++.h>
#define int long long
#define inf 0x3f3f3f3f3f3f3f3f
#define N 5005
using namespace std;
const int Mod=998244353;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-'){fl=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*fl;
}
int n,x,y,g[N][N],f[N][N],maxdep[N],inv[N],sz[N];
vector<int>vec[N];
int ksm(int x,int k)
{
	int ans=1;
	while(k)
	{
		if(k&1)ans=ans*x%Mod;
		x=x*x%Mod;k>>=1;
	}
	return ans;
}
int dpg[2][N],Dpg[N],dpf[2][N],Dpf[N],tmpg[N],tmpf[N];
int val[N],id[N],jc[N],fjc[N],invg[N];
void dfs(int x,int fa)
{
	maxdep[x]=1;sz[x]=1;
	int cnt=0;
	for(auto y:vec[x])
	{
		if(y==fa)continue;
		dfs(y,x);cnt++;
		maxdep[x]=max(maxdep[x],maxdep[y]+1);
		sz[x]+=sz[y];
	}
	if(cnt==0)
	{
		g[x][1]=1;
		return;
	}
	for(int i=0;i<=n;i++)dpg[0][i]=dpg[1][i]=0;
	dpg[0][0]=1;
	for(int i=0;i<=n;i++)dpf[0][i]=dpf[1][i]=0;
	int sum=0,t=0;
	for(auto y:vec[x])
	{
		if(y==fa)continue;
		t^=1;
		for(int i=0;i<=n;i++)dpf[t][i]=dpg[t][i]=0;
		for(int i=1;i<=maxdep[y];i++)
			for(int j=0;j<=sum;j++)
			{
				(dpg[t][i+j]+=g[y][i]*dpg[t^1][j])%=Mod;
				(dpf[t][i+j]+=f[y][i]*dpg[t^1][j]%Mod*g[y][i]+g[y][i]*dpf[t^1][j])%=Mod;
			}
		sum+=maxdep[y];
	}
//	cout<<x<<':'; 
//	for(int i=1;i<=sum;i++)
//		cout<<dpf[t][i]<<' ';
//	cout<<'\n';
	for(auto y:vec[x])
	{
		if(y==fa)continue;
		for(int i=0;i<=n;i++)
		{
			tmpg[i]=dpg[t][i];
			tmpf[i]=dpf[t][i];
			Dpg[i]=Dpf[i]=0;
		}
		int Inv=ksm(g[y][maxdep[y]],Mod-2);
		for(int i=sum-maxdep[y];i>=0;i--)
		{
			Dpg[i]=tmpg[i+maxdep[y]]*Inv%Mod;
			Dpf[i]=(tmpf[i+maxdep[y]]+Mod-f[y][maxdep[y]]*g[y][maxdep[y]]%Mod*Dpg[i]%Mod)%Mod*Inv%Mod;
			for(int j=1;j<=maxdep[y];j++)
			{
				(tmpg[i+j]+=Mod-Dpg[i]*g[y][j]%Mod)%=Mod;
				(tmpf[i+j]+=Mod-(f[y][j]*Dpg[i]%Mod*g[y][j]+g[y][j]*Dpf[i])%Mod)%=Mod;
			}
		}
//		cout<<x<<' '<<y<<':';
//		for(int i=0;i<=sum-maxdep[y];i++)cout<<Dpf[i]<<' ';
//		cout<<'\n';
		for(int i=1;i<=maxdep[y];i++)
			for(int j=0;j<=sum-maxdep[y];j++)
			{
				(g[x][i+1]+=inv[i+j]*i%Mod*Dpg[j]%Mod*g[y][i]%Mod)%=Mod;
				(f[x][i+1]+=inv[i+j]*i%Mod*((Dpf[j]*g[y][i]+g[y][i]*f[y][i]%Mod*Dpg[j]+(sz[x]-sz[y]-1)*Dpg[j]%Mod*g[y][i])%Mod)%Mod)%=Mod;
			}
	}
	cnt=0;
	for(int i=1;i<=n;i++)
		if(g[x][i]!=0)
		{
			val[++cnt]=g[x][i];
			id[cnt]=i;
		}
	jc[0]=1;
	for(int i=1;i<=cnt;i++)jc[i]=jc[i-1]*val[i]%Mod;
	fjc[cnt]=ksm(jc[cnt],Mod-2);
	for(int i=cnt-1;i>=1;i--)fjc[i]=fjc[i+1]*val[i+1]%Mod;
	for(int i=1;i<=n;i++)invg[i]=0;
	for(int i=1;i<=cnt;i++)invg[id[i]]=fjc[i]*jc[i-1]%Mod;
	for(int i=1;i<=n;i++)
		f[x][i]=f[x][i]*invg[i]%Mod;
	return ;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=N-5;i++)inv[i]=ksm(i,Mod-2);
	read();
	int T=read();
	while(T--)
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			x=read();y=read();
			vec[x].push_back(y);
			vec[y].push_back(x);
		}
		dfs(1,0);
		int sum=0;
		for(int i=1;i<=n;i++)
			(sum+=f[1][i]*g[1][i])%=Mod;
		cout<<sum<<'\n';
		memset(g,0,sizeof(g));
		memset(f,0,sizeof(f));
		for(int i=1;i<=n;i++)vec[i].clear();
	}
	return 0;
}
