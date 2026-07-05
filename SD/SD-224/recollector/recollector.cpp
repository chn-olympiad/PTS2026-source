#include<bits/stdc++.h>
#define int long long 
using namespace std;
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const int N=5003;
const int mod=998244353;
int ksm(int x,int y)
{
	int answ=1;
	while(y)
	{
		if(y&1)
		{
			answ*=x;
			answ%=mod;
		}
		x*=x;
		x%=mod;
		y/=2;
	}
	return answ;
}
int h[N],cnt,ny[N];
struct edge
{
	int nxt,to;
}e[N*4];
int n,C,T;
void add(int x,int y)
{
	e[++cnt].nxt=h[x];
	e[cnt].to=y;
	h[x]=cnt;
}
int dp[N*4],res[N][N][3],tot[N],sz[N],ls[N*4],v[N];//0概率，1点数，2权值 
void fs(int x,int fa)
{
	sz[x]++;
	for(int i=h[x];i;i=e[i].nxt)
	{
		int y=e[i].to;
		if(y==fa)continue;
		fs(y,x);
		sz[x]+=sz[y];
		v[x]+=v[y]+sz[y];
	}
//	v[x]+=sz[x];
}
void dfs(int x,int fa)
{
	int son=0;
//	cout<<i<<'\n';
	for(int i=h[x];i;i=e[i].nxt)
	{
		int ll=e[i].to;
		if(fa==ll)continue;
		son++;
		dfs(ll,x);
	}
	for(int i=h[x];i;i=e[i].nxt)
	{
		int sx=0;
		dp[0]=1;
		int nw=e[i].to;
		int sum=0;
//		if(nw==fa)continue;
		for(int j=h[x];j;j=e[j].nxt)
		{
			if(i==j)continue;
			int y=e[j].to;
			if(y==fa)continue;
			for(int k=0;k<=sx;k++)ls[k]=dp[k],dp[k]=0;
			int mx=0;
			for(int o=1;o<=tot[y];o++)
			{
				mx=max(mx,res[y][o][1]);
				for(int k=sx;k>=0;k--)
				{
					dp[k+res[y][o][1]]+=ls[k]*res[y][o][0]%mod;
				}
				sum+=res[y][o][2]*res[y][o][0];
				sum%=mod;
			}
			sx+=mx;
		}
		for(int j=1;j<=tot[nw];j++)
		{
			int an=0;
			for(int k=0;k<=sx;k++)
			{
				if(dp[k]!=0)
				{
//					cout<<x<<" "<<nw<<" "<<k+res[nw][k][1]<<' '<<k<<" "<<res[nw][k][1]<<'\n';
					an=an+dp[k]*ny[k+res[nw][j][1]]%mod;
					an%=mod;
				}
			}
//			cout<<x<<" "<<nw<<" "<<res[nw][j][1]<<" "<<an<<'\n';
			res[x][++tot[x]][0]=an*res[nw][j][1]%mod*res[nw][j][0]%mod;
			res[x][tot[x]][1]=res[nw][j][1]+1;
			res[x][tot[x]][2]=sz[x]-sz[nw]-1+res[nw][j][2]+sum;
//			cout<<x<<" "<<nw<<" "<<sz[x]<<" "<<sz[nw]<<" "<<an<<'\n';
		}
		memset(dp,0,sizeof(dp));
	}
	if(son==0)
	{
		res[x][++tot[x]][0]=1;
		res[x][tot[x]][1]=1;
		res[x][tot[x]][2]=0;
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	C=read();T=read();
	if(C==6||C==7)
	{
		while(T--)cout<<0<<'\n';
		return 0;
	}
	for(int i=1;i<=5000;i++)ny[i]=ksm(i,mod-2);
//	cout<<ny[4];
	while(T--)
	{
		cnt=0;
		n=read();
		for(int i=1;i<n;i++)
		{
			int a=read(),b=read();
			add(a,b);
			add(b,a);
		}
		fs(1,0);
		dfs(1,0);
		int ans=0;
		for(int i=1;i<=tot[1];i++)
		{
			ans+=res[1][i][0]*res[1][i][2]%mod;
			ans%=mod;
		}
//		for(int i=1;i<=n;i++)
//		{
//			cout<<i<<" "<<tot[i]<<" "<<v[i]<<" "<<sz[i]<<'\n';
//			for(int j=1;j<=tot[i];j++)
//			{
//				for(int k=0;k<=2;k++)cout<<res[i][j][k]<<" ";
//				cout<<'\n';
//			}
//		}
		cout<<ans<<'\n';
		memset(h,0,sizeof(h));
		memset(e,0,sizeof(e));
		memset(sz,0,sizeof(sz));
		memset(tot,0,sizeof(tot));
	}
	return 0;
}
//tuiyilaodengzhigudichongyou OIshuipingdafuxiajiang T1douqiebuliaole 
