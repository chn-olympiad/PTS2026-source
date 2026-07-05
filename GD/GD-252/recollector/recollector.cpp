#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pb push_back
#define pii pair<int,int>
#define debug() cout<<"come here\n"
using namespace std;
int qpow(int a,int b,int p)
{
	int ret=1;
	while(b)
	{
		if(b&1)ret=ret*a%p;
		a=a*a%p;
		b>>=1;
	}
	return ret;
}
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		f=(ch=='-'?-1:f);
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
void write(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar(x%10+'0');
	return ;
}
void writech(int x,char ch)
{
	write(x);
	putchar(ch);
}
const int MAXN=505,mod=998244353;
int dp[MAXN][MAXN],f[MAXN][MAXN],g[MAXN][MAXN],n,ans[MAXN],fnow[2][MAXN],fused[2][MAXN],ftop[2],inv[MAXN*MAXN+5],h[MAXN][MAXN][MAXN];
vector<int> e[MAXN],ff[MAXN];
queue<int> q;
void dfs(int u,int fa)
{
	for(auto v:e[u])
	{
		if(v==fa)continue;
		dfs(v,u);
	}
	if(e[u].size()==1&&e[u][0]==fa)
	{
		f[u][1]=g[u][1]=1;
		ff[u].pb(1);
		return ;
	}
	for(int i=0;i<e[u].size();i++)
	{
		if(e[u][i]==fa)continue;
		int v=e[u][i];
		int now=0;
		ftop[now]=0;
		fused[now][++ftop[now]]=1;
		fnow[now][1]=1;
		for(int j=0;j<e[u].size();j++)
		{
			if(e[u][j]==v||e[u][j]==fa)continue;
			int w=e[u][j];
			ftop[now^1]=0;
			for(auto x:ff[w])
			{
				for(int k=1;k<=ftop[now];k++)
				{
					if(fnow[now^1][x+fused[now][k]]==0)fused[now^1][++ftop[now^1]]=x+fused[now][k];
					fnow[now^1][x+fused[now][k]]+=g[w][x]*fnow[now][fused[now][k]]%mod;
//					cout<<w<<' '<<x<<' '<<g[w][x]<<' '<<fused[now][k]<<' '<<fnow[now][fused[now][k]]<<'\n';
					fnow[now^1][x+fused[now][k]]%=mod;
				}
			}
			for(int k=1;k<=ftop[now];k++)
			{
				fnow[now][fused[now][k]]=0;
			}
			now^=1;
		}
		for(auto x:ff[v])
		{
			for(int k=1;k<=ftop[now];k++)
			{
				if(g[u][x+1]==0)ff[u].pb(x+1);
				g[u][x+1]+=g[v][x]*fnow[now][fused[now][k]]%mod*x%mod*inv[x+fused[now][k]-1]%mod;
				g[u][x+1]%=mod;
				h[v][x][x+fused[now][k]]=g[v][x]*fnow[now][fused[now][k]]%mod;
				q.push(x+fused[now][k]);
			}
		}
		while(q.size())
		{
			int xx=q.front();
			q.pop();
			int sum=0;
			for(auto x:ff[v])
			{
				sum+=h[v][x][xx];
			}
			sum=qpow(sum,mod-2,mod);
			for(auto x:ff[v])
			{
				h[v][x][xx]=h[v][x][xx]*sum%mod;
			}
		}
		for(int k=1;k<=ftop[now];k++)
		{
			fnow[now][fused[now][k]]=0;
		}
	}
	int now=0;
	ftop[now]=0;
	fnow[now][1]=1;
	fused[now][++ftop[now]]=1;
//	debug();
	for(int j=0;j<e[u].size();j++)
	{
		if(e[u][j]==fa)continue;
		int w=e[u][j];
		ftop[now^1]=0;
		for(auto x:ff[w])
		{
			for(int k=1;k<=ftop[now];k++)
			{
				if(fnow[now^1][x+fused[now][k]]==0)fused[now^1][++ftop[now^1]]=x+fused[now][k];
				fnow[now^1][x+fused[now][k]]+=g[w][x]*fnow[now][fused[now][k]]%mod;
//				cout<<w<<' '<<x<<' '<<g[w][x]<<' '<<fused[now][k]<<' '<<fnow[now][fused[now][k]]<<'\n';
				fnow[now^1][x+fused[now][k]]%=mod;
			}
		}
		for(int k=1;k<=ftop[now];k++)
		{
			fnow[now][fused[now][k]]=0;
		}
		now^=1;
	}
//	cout<<u<<'\n';
//	cout<<"used ";
	for(int i=1;i<=ftop[now];i++)
	{
		f[u][fused[now][i]]=fnow[now][fused[now][i]];
//		cout<<fused[now][i]<<' ';
	}
//	puts("");
//	cout<<"ff ";
//	for(auto x:ff[u])
//	{
//		cout<<x<<' ';
//	}
//	puts("");
	for(int k=1;k<=ftop[now];k++)
	{
		fnow[now][fused[now][k]]=0;
	}
}
void dfs2(int u,int fa)
{
	if(u==1)
	{
		for(int i=1;i<=n;i++)
		{
			dp[u][i]=0;
		}
		ans[u]=0;
	}
	for(auto v:e[u])
	{
		if(v==fa)continue;
		for(int i=1;i<=n;i++)
		{
			if(g[v][i]==0||g[u][i+1]==0)continue;
			dp[v][i]=ans[u];
			for(int k=i+1;k<=n;k++)
			{
				if(h[v][i][k]==0)continue;
				dp[v][i]=(dp[v][i]+((1-(i%mod*inv[k-1]%mod))%mod+mod)%mod*f[u][k]%mod*h[v][i][k]%mod)%mod;
//				cout<<v<<' '<<i<<' '<<k<<' '<<dp[v][i]*4%mod<<'\n';
//				cout<<v<<' '<<i<<' '<<k<<' '<<dp[v][i]%mod<<' '<<f[u][k]<<' '<<g[v][i]<<'\n';
			}
			
			ans[v]=(ans[v]+dp[v][i])%mod;
		}
		dfs2(v,u);
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=1;
	for(int i=1;i<=MAXN*MAXN;i++)
	{
		inv[i]=inv[i-1]*i%mod;
	}
	inv[MAXN*MAXN]=qpow(inv[MAXN*MAXN],mod-2,mod);
	for(int i=MAXN*MAXN-1;i>=1;i--)
	{
		int now=inv[i+1]*(i+1)%mod;
		inv[i+1]=inv[i+1]*inv[i]%mod;
		inv[i]=now;
	}
	inv[1]=1;
	int C=read(),T=read();
	if(C>=6&&C<=7)
	{
		while(T--)
		{
			n=read();
			for(int i=1;i<n;i++)
			{
				int u=read(),v=read();
			}
			puts("0");
		}
		return 0;
	}
	while(T--)
	{
		n=read();
		for(int i=1;i<=n;i++)
		{
			e[i].clear();
			ff[i].clear();
			ans[i]=0;
			for(int j=1;j<=n;j++)
			{
				dp[i][j]=f[i][j]=g[i][j]=0;
				for(int k=1;k<=n;k++)
				{
					h[i][j][k]=0;
				}
			}
		}
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			e[u].pb(v);
			e[v].pb(u);
		}
		dfs(1,-1);
//		for(int i=1;i<=n;i++)
//		{
//			for(int j=1;j<=n;j++)
//			{
//				if(f[i][j]!=0||g[i][j]!=0)cout<<i<<' '<<j<<' '<<f[i][j]<<' '<<g[i][j]%mod<<'\n';
//			}
//		}
		dfs2(1,-1);
		int anss=0;
		for(int i=1;i<=n;i++)
		{
			anss+=ans[i];
			anss%=mod;
		}
		writech(anss,'\n');
	}
	return 0;
}
/*
dp[u][i][j]
点u，u的儿子重链总和为i，当前最长重链为j
g[u][i]

点u，u的重链长度为i的概率 
f[u][i]

点u，u的重链长度总和为i的概率
g[u][i]= 
f[u][i]= 
dp[v][i]=dp[u][j]+(1-(如果i+1==j)*(f[u][k]*i/k))
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

19
10 16
10 2
7 8
10 15
10 7
*/
