#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+10,mod=998244353;
int c,t,n,ans,dep[N],siz[N];
vector<int> e[N],p[N],f[N];
int qpow(int x,int y)
{
	int ret=1;
	while(y)
	{
		if(y&1)
		{
			ret=ret*x%mod;
		}
		x=x*x%mod;
		y/=2;
	}
	return ret;
}
void pre(int x,int fa)
{
	dep[x]=0;
	siz[x]=1;
	for(auto y:e[x])
	{
		if(y==fa)
		{
			continue;
		}
		pre(y,x);
		dep[x]=max(dep[y],dep[x]);
		siz[x]+=siz[y];
	}
	dep[x]++;
}
void dfs(int x,int fa)
{
	if(e[x].size()==1&&x!=1)
	{
		p[x].push_back(0);
		p[x].push_back(1);
		f[x].push_back(0);
		f[x].push_back(0);
		return;
	}
	int m=e[x].size()-1;
	vector<int> np[m+3],mp[m+3];
	int sn[m+3];
	for(int i=0;i<=dep[x];i++)
	{
		p[x].push_back(0);
		f[x].push_back(0);
	}
	int cnt=0,ind=0;
	np[0].push_back(1);
	for(auto y:e[x])
	{
		if(y==fa)
		{
			continue;
		}
		dfs(y,x);
		sn[ind+1]=y;
		for(int i=0;i<=cnt+dep[y];i++)
		{
			np[ind+1].push_back(0);
		}
		for(int i=0;i<=cnt;i++)
		{
			for(int j=0;j<=dep[y];j++)
			{
				np[ind+1][i+j]=(np[ind+1][i+j]+np[ind][i]*p[y][j]%mod)%mod;
			}
		}
		ind++;
		cnt+=dep[y];
	}
	cnt=0;
	mp[ind+1].push_back(1);
	for(int k=ind;k;k--)
	{
		int y=sn[k];
		for(int i=0;i<=cnt+dep[y];i++)
		{
			mp[k].push_back(0);
		}
		for(int i=0;i<=cnt;i++)
		{
			for(int j=0;j<=dep[y];j++)
			{
				mp[k][i+j]=(mp[k][i+j]+mp[k+1][i]*p[y][j]%mod)%mod;
			}
		}
		cnt+=dep[y];
	}
	vector<int> ls;
	for(int i=0;i<=cnt;i++)
	{
		ls.push_back(0);
	}
	for(int k=1;k<=ind;k++)
	{
		for(int j=0;j<=cnt;j++)
		{
			ls[j]=0;
		}
		for(int j=0;j<np[k-1].size();j++)
		{
			for(int w=0;w<mp[k+1].size();w++)
			{
				ls[j+w]=(ls[j+w]+np[k-1][j]*mp[k+1][w]%mod)%mod;
			}
		}
		for(int j=0;j<=cnt;j++)
		{
			if(ls[j]==0)
			{
				continue;
			}
			for(int i=1;i<=dep[sn[k]];i++)
			{
				p[x][i+1]=(p[x][i+1]+ls[j]*p[sn[k]][i]%mod*i%mod*qpow(i+j,mod-2)%mod)%mod;
				f[x][i+1]=(f[x][i+1]+ls[j]*p[sn[k]][i]%mod*i%mod*qpow(i+j,mod-2)%mod*siz[sn[k]]%mod)%mod;
			}
		}
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int x,y;
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			e[i].clear();
			p[i].clear();
			f[i].clear();
			dep[i]=siz[i]=0;
		}
		for(int i=1;i<n;i++)
		{
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		pre(1,0);
		dfs(1,0);
		ans=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=dep[i];j++)
			{
				ans=(ans+f[i][j])%mod;
			}
		}
		ans=mod-ans;
		for(int i=2;i<=n;i++)
		{
			ans=(ans+siz[i])%mod;
		}
		cout<<ans<<"\n";
	}
}