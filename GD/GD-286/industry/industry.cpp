#include<bits/stdc++.h>
using namespace std;
int c;
int n,q;
int s,t,ox,oy,r;
const int N=2007;
int f[N][N],siz[N];
int h[N],e[2*N],ne[2*N],idx;
vector<int>xx,yy,zz;
int pre[N];
int cnt[N];
void add(int u,int v)
{
	e[idx]=v;
	ne[idx]=h[u];
	h[u]=idx++;
}
void dfs(int x,int fa)
{
	siz[x]=1;
	for(int i=h[x];i!=-1;i=ne[i])
	{
		int j=e[i];
		if(j==fa)
		continue;
		dfs(j,x);
		siz[x]+=siz[j];
	}
}
void dg(int x,int fa,int mb)
{
	if(x==mb)
	{
		int t=mb;
		while(t)
		{
			zz.push_back(t);
			t=pre[t];
		}
		return ;
	}
	for(int i=h[x];i!=-1;i=ne[i])
	{
		int j=e[i];
		if(j==fa)
		continue;
		pre[j]=x;
		dg(j,x,mb);
	}
}
int main()
{
	freopen("industry.in","r",stdin);
freopen("industry.out","w",stdout);
	memset(h,-1,sizeof(h));
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	for(int i=1;i<=n;i++)
	{
		memset(siz,0,sizeof(siz));
		dfs(i,0);
		memset(cnt,0,sizeof(cnt));
		for(int j=1;j<=n;j++)
		cnt[siz[j]]++;
		for(int j=1;j<=n;j++)
		{
			f[i][j]=1+(n-cnt[siz[j]]*siz[j]);
			
			cout<<i<<' '<<j<<' '<<f[i][j]<<endl;
		}
	}
	cin>>q;
	while(q--)
	{
		xx.clear(),yy.clear(),zz.clear();
		cin>>s>>t>>ox>>oy>>r;
		memset(pre,0,sizeof(pre));
		dg(s,0,t);
		if(ox==0)
		xx.push_back(s);
		if(ox==1)
		{
			for(int i:zz)
			xx.push_back(i);
		}
		if(oy==0)
		yy.push_back(t);
		if(oy)
		{
			for(int i:zz)
			yy.push_back(i);
		}
		int ans=0;
	//	cout<<xx.size()<<' '<<yy.size()<<'\n';
		for(auto i:xx)
		{
			for(auto j:yy)
			{
				if(f[i][j]<=r)
				ans++;
			//	cout<<i<<' '<<j<<endl;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}


