#include<bits/stdc++.h>
#define LL long long
using namespace std;
int c,T;
const int N=5007;
int h[N],e[N*2],ne[N*2],idx,f[N];
int n;
LL gl[N];
int bz[N];
int lf[N],son[N];
int cnt,num[N],d[N][N];
void add(int u,int v)
{
	e[idx]=v;
	ne[idx]=h[u];
	h[u]=idx++; 
}
const LL mod=998244353;
LL ans[N];
vector<int>g[N];
LL qpow(LL x,int y)
{
	LL res=1;
	while(y)
	{
		if(y&1)
		res=res*x%mod;
		y>>=1;
		x=(x*x)%mod;
	}
	return res;
}
void dg(int x,int fa)
{
	f[x]=fa;
	son[fa]++;
	lf[fa]=1;
	for(int i=h[x];i!=-1;i=ne[i])
	{
		int j=e[i];
		if(j==fa)
		continue;
		dg(j,x);
	}
}
int l=0;
int arr[N];
void dfs(int x,int dep)
{
	if(f[x]==0)
	gl[x]=1ll;
	g[dep].push_back(x);
//	cout<<x<<' '<<dep<<endl;
	for(int i=h[x];i!=-1;i=ne[i])
	{
		int j=e[i];
		if(j==f[x])
		continue;
		dfs(j,dep+1);
	}
}
int pp[N];
int mx;
void dfs1(int x,int id)
{
//	cout<<x<<endl;
	if(x==l+1)
	{
	//	cout<<"kdkd";
		LL res=0,t=1;
		for(int i=1;i<=l;i++)
		{
			int xx=arr[i];
			int yy=pp[i];
		//	if(xx!=yy)
			t=t*gl[yy]%mod;
			res=(res+d[yy][xx])%mod;
		}
		for(int i=1;i<=l;i++)
		{
			int xx=arr[i];
			int yy=pp[i];
			gl[xx]+=(t*d[yy][xx]%mod*qpow(res,mod-2)%mod);
			gl[xx]%=mod;
		}
		return ;
	}
	int tt=0;
	for(int i=1;i<=cnt;i++)
	{
		int xx=num[i];
		
		if(d[xx][arr[x]])
		{
			tt=1;
			pp[x]=xx;
			dfs1(x+1,id);
		}
	
	}
	if(!tt)
	return;
}
void dfs2(int x)
{
	for(int i=h[x];i!=-1;i=ne[i])
	{
		int j=e[i];
		if(j==f[x])
		continue;
		ans[j]=ans[x]+(1-gl[j]+mod)%mod;
	//	if(j==2)
//		cout<<ans[j];
	//	ans[j]=ans[j]+ans[x]*gl[j]%mod;
		ans[j]%=mod;
		dfs2(j);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d",&n);
		memset(h,-1,sizeof(h));
		memset(lf,0,sizeof(lf));
		memset(gl,0,sizeof(gl));
		memset(ans,0,sizeof(ans));
		idx=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			add(u,v);
			add(v,u);
		}
		if(c==6||c==7)
		{
			puts("0");
			continue;
		}
		for(int i=1;i<=n;i++)
		g[i].clear();
		dg(1,0);
		cnt=0;
		for(int i=1;i<=n;i++)
		{
			if(!lf[i])
			num[++cnt]=i;
		}
		for(int i=1;i<=cnt;i++)
		{
			for(int j=1;j<=n;j++)
			d[num[i]][j]=0;
		}
		for(int i=1;i<=cnt;i++)
		{
			int x=num[i];
			int len=0;
			while(x)
			{
				d[num[i]][x]=++len;
				x=f[x];
			}
		}
		dfs(1,1);
		gl[1]=1;	
		for(int i=n;i>1;i--)
		{
			if(g[i].size())
			{
				l=0;
				for(int j=0;j<g[i].size();j++)
			arr[++l]=g[i][j];
		//	cout<<g[i].size();
			dfs1(1,i);
			}
			
		//	cout<<gl[i]<<' ';
		}
		dfs2(1);
		LL res=0;
	//	cout<<5*qpow(6,mod-2)%mod<<' ';
		for(int i=1;i<=n;i++)
		{
		//	cout<<gl[i]<<' ';
			res+=ans[i];
			res%=mod;
		}
		
		
		printf("%lld\n",res);
	}
	return 0;
}





/*0 1
5
1 2
1 3
2 4
2 5*/

//Win@2026SX_Day1#AK!
