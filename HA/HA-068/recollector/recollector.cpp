#include<bits/stdc++.h>
#define ll long long
using namespace std;
vector<int> son[5010];
const ll p=998244353;
ll power(ll x,ll y)
{
	ll r=1;
	while(y)
	{
		if(y&1)r*=x,r%=p;
		y>>=1;
		x*=x;x%=p;
	}
	return r;
}int n;
ll f[5010][5010];//
int a[5010];
ll g[5010];
ll ss;
void dfss(int v,int i,int fa)
{
	
	if(son[v][i]==fa&&i<son[v].size())dfss(v,i+1,fa);
	//if(v==1)cout<<v<<" "<<i<<" "<<fa<<" "<<son[v].size()<<endl;
	if(i==son[v].size())
	{
		ll sum=ss,sum2=0;
		for(int j=0;j<son[v].size();j++)
		{
			if(son[v][j]==fa)continue;
			sum*=f[son[v][j]][a[j]];sum%=p;
			sum2+=a[j];
		}
		//if(v==1)cout<<114514<<" "<<sum<<endl;
		sum2%=p;
		sum=power(sum2,p-2)*sum%p;
		for(int j=0;j<son[v].size();j++)
		{
			int u=son[v][j];if(u==fa)continue;
			f[v][a[j]+1]+=a[j]*sum%p;
			f[v][a[j]+1]%=p;
			g[u]+=(sum2-a[j]+p)%p*sum%p;
			g[u]%=p;
		}
		return;
	}
	for(int j=1;j<=n;j++)
	{
		if(f[son[v][i]][j])a[i]=j,dfss(v,i+1,fa);
	}
}
void dfs(int v,int fa)
{
//	cout<<v<<endl;
	for(int u:son[v])
	{
		if(u==fa)continue;
		dfs(u,v);
	}
	if(son[v].size()>1||v==1)
	{
		ss=1;
		for(int u:son[v])
		{
			if(u==fa)continue;
			ll s=0;
			for(int j=1;j<=n;j++)
			{
				s+=f[u][j];
			}
			ss*=s%p;
			ss%=p;
		}	
		ss=power(ss,p-2);
		dfss(v,0,fa);
	}
	else f[v][1]=1;
//	cout<<v<<endl;
}
void dfs2(int v,int fa)
{
	for(int u:son[v])
	{
		if(u==fa)continue;
		g[u]+=g[v];
		g[u]%=p;
		dfs2(u,v);
	}
}
int main()
{
	//cout<<power(3,p-2)<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		memset(f,0,sizeof f);
		memset(g,0,sizeof g);
		
		cin>>n;
		if(n==1)
		{
			cout<<0<<'\n';
			continue;
		}
		for(int i=1;i<=n;i++)son[i].clear();
		for(int i=1;i<n;i++)
		{
			int v,u;
			cin>>v>>u;
			son[v].push_back(u);
			son[u].push_back(v);		
		}
		
		dfs(1,0);
		//for(int i=1;i<=n;i++)cout<<g[i]<<" ";
		//cout<<endl;
		dfs2(1,0);//for(int i=1;i<=n;i++)
//		{
//			for(int j=1;j<=n;j++)
//			{
//				cout<<f[i][j]<<" ";
//			}
//			cout<<endl;
//		}
		ll ans=0;
		for(int i=1;i<=n;i++)ans+=g[i];
		ans%=p;
		cout<<ans<<endl;
	}
	return 0;
}

