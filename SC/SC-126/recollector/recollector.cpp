#include <iostream>
#include <cstdio>
#include <vector>
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
const int N=5e3+5,mod=998244353;
int C,T,n,ans,inv[N],f[N][N],sz[N],g[N][N],t[N][N],d[N];
vector<int> e[N];
void init()
{
	inv[1]=1;
	for(int i=2;i<=5e3;i++) inv[i]=(mod-mod/i)*1ll*inv[mod%i]%mod;
}
void dfs(int u,int fa)
{
//	cout<<u<<' '<<fa<<endl;
	sz[u]=1;
	d[u]=1;
	if(e[u].size()==1&&fa)
	{
		f[u][1]=1;
		return;
	}
	int cnt=0;
	vector<int> son,s1,s2;
	son.push_back(0);
	for(auto it=e[u].begin();it!=e[u].end();it++)
	{
		int v=*it;
		if(v==fa) continue;
		dfs(v,u);
		d[u]=max(d[u],d[v]+1);
		sz[u]+=sz[v];
		son.push_back(v);
		cnt++;
	}
	s1.resize(cnt+1);
	s2.resize(cnt+2);
	for(int i=1;i<=cnt;i++) s1[i]=s1[i-1]+d[son[i]];
	for(int i=cnt;i>=1;i--) s2[i]=s2[i+1]+d[son[i]];
	son.push_back(0);
	g[0][0]=t[0][0]=1;
	for(int i=1;i<=cnt;i++)
	{
		int v=son[i];
		for(int j=i-1;j<=s1[i-1];j++)
		{
			for(int k=1;k<=d[v];k++)
			{
				g[v][j+k]+=g[son[i-1]][j]*1ll*f[v][k]%mod;
				g[v][j+k]%=mod;
			}
		}
	}
	for(int i=cnt;i>=1;i--)
	{
		int v=son[i];
		for(int j=cnt-i;j<=s2[i+1];j++)
		{
			for(int k=1;k<=d[v];k++)
			{
				t[v][j+k]+=t[son[i+1]][j]*1ll*f[v][k]%mod;
				t[v][j+k]%=mod;
			}
		}
	}
	for(int i=1;i<=cnt;i++)
	{
		int v=son[i];
		vector<int> tmp;
		tmp.resize(n+1);
		for(int j=i-1;j<=s1[i-1];j++)
		{
			for(int k=cnt-i;k<=s2[i+1];k++)
			{
				tmp[j+k]+=g[son[i-1]][j]*1ll*t[son[i+1]][k]%mod;
				tmp[j+k]%=mod;
			}
		}
//		cout<<v<<':';
//		for(int j=0;j<=n;j++) cout<<tmp[j]<<' ';
//		cout<<endl;
		for(int j=1;j<=d[v];j++)
		{
			for(int k=cnt-1;k<=s1[i-1]+s2[i+1];k++)
			{
				int val=f[v][j]*1ll*tmp[k]%mod*inv[j+k]%mod*j%mod;
				ans+=sz[v]*1ll*val%mod;
				ans%=mod;
				f[u][j+1]+=val;
				f[u][j+1]%=mod;
//				cout<<u<<' '<<v<<' '<<j<<' '<<tmp[k]<<' '<<val<<' '<<ans<<' '<<sz[v]<<endl;
			}
		}
	}
}
int main()
{
//	freopen("recollector7.in","r",stdin);
//	freopen("cdo.out","w",stdout);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
//	cout<<mod+1-inv[2]<<endl;
	C=read();
	T=read();
	while(T--)
	{
		n=read();
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			u=read();
			v=read();
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) f[i][j]=g[i][j]=t[i][j]=0;
		ans=0;
		dfs(1,0);
//		for(int i=1;i<=n;i++)
//			for(int j=1;j<=n;j++) cout<<i<<' '<<j<<':'<<f[i][j]<<endl;
		ans=mod-ans;
		for(int i=2;i<=n;i++)
		{
			ans+=sz[i];
			ans%=mod;
		}
		print(ans);
		putchar('\n');
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/