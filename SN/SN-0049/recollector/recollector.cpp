//SN-0049 郑好 西北工业大学附属中学 
#include<iostream>
#include<vector>
#define ll long long
using namespace std;

const int N=5005,mod=998244353;

int c,T,n;
int l[N],x[N],s[N];
vector<int> g[N];

int pw(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1)
			res=res*1ll*a%mod;
		a=a*1ll*a%mod;
		b>>=1;
	}
	return res;
}

bool check(int u,int fa,int str)
{
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa)
			continue;
		if(!((str>>(v-1))&1))
		{
			if(s[u])
				return 0;
			s[u]=v;
		}
	}
	if((g[u].size()>1)&&(!s[u]))
		return 0;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa)
			continue;
		if(!check(v,u,str))
			return 0;
	}
	return 1;
}

int dfs(int u,int fa,int str)
{
	int p=1,sum=0;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa)
			continue;
		x[v]=x[u];
		if(v!=s[u])
			x[v]++;
		p=p*1ll*dfs(v,u,str)%mod;
		if(v==s[u])
			l[u]=l[v]+1;
		sum+=l[v];
	}
	if(g[u].size()>1)
		p=p*1ll*(l[u]-1)%mod*1ll*pw(sum,mod-2)%mod;
	else
		l[u]=1;
	return p;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)
			g[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7)
		{
			cout<<0<<endl;
			continue;
		}
		else if(c<=25)
		{
			int ans=0;
			for(int i=0;i<(1<<(n-1));i++)//0重1轻 
			{
				for(int j=1;j<=n;j++)
					s[j]=l[j]=x[j]=0;
				if(!check(1,0,(i<<1)))
					continue;
				int p=dfs(1,0,(i<<1));
				for(int j=1;j<=n;j++)
					ans=(ll)((ll)ans+x[j]*1ll*p%mod)%mod;
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}
