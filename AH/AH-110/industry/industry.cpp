#include<bits/stdc++.h>
using namespace std;
long long c,n,u,v,m,s,t,ox,oy,r,in[100005],x,cnt,ans,siz[100005];
vector<long long> e[100005],X,Y,rao;
void dfs(long long w,long long nans,long long fa)
{
	if (w==t) ans=nans;
	long long len=e[w].size();
	for (int i=0;i<len;i++)
	{
		long long to=e[w][i];
		if (to==fa) continue;
		dfs(to,nans+1,w);
	}
	return;
}
void dfs2(long long w,long long fa)
{
	siz[w]=1;
	long long len=e[w].size();
	if (len==0)
	{
		return;
	}
	for (int i=0;i<len;i++)
	{
		long long to=e[w][i];
		if (fa==to) continue;
		dfs2(to,w);
		siz[w]+=siz[to];
	}
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	if (c==1)
	{
		x=0;
		memset(in,0,sizeof(in));
		for (int i=1;i<n;i++)
		{
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
			in[u]++;
			in[v]++;
		}
		for (int i=1;i<=n;i++)
		{
			if (in[i]==n-1)
			{
				x=i;
			}
		}
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			X.clear();
			Y.clear();
			if (ox==0) X.push_back(s);
			if (oy==0) Y.push_back(t);
			if (ox==1)
			{
				X.push_back(s);
				if (s==x) X.push_back(t);
				else
				{
					X.push_back(x);
					X.push_back(t);
				}				
			}
			if (oy==1)
			{
				Y.push_back(s);
				if (s==x) Y.push_back(t);
				else
				{
					Y.push_back(x);
					Y.push_back(t);
				}
			}
			cnt=0;
			long long lenx=X.size(),leny=Y.size();
			for (int i=0;i<lenx;i++)
			{
				for (int j=0;j<leny;j++)
				{
					long long f=0;
					if (X[i]==x)
					{
						if (Y[j]==x) f=1;
						else f=2;
					}
					else
					{
						if (X[i]==Y[j]) f=1;
						else if (Y[j]==x) f=2;
						else f=3;
					}
					if (f<=r) cnt++;
				}
			}
			cout<<cnt<<"\n";
		}
	}
	else if (c==2)
	{
		x=0;
		memset(in,0,sizeof(in));
		for (int i=1;i<n;i++)
		{
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
			in[u]++;
			in[v]++;
		}
		for (int i=1;i<=n;i++)
		{
			if (in[i]==n-1)
			{
				x=i;
			}
		}
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			cnt=0;
			if (ox==1&&oy==1)
			{
				ans=0;
				dfs(s,1,0);
				cnt=ans;
			}
			else if (ox!=oy)
			{
				cnt=1;
			}
			else
			{
				if (s==t) cnt=1;
				else cnt=0;
			}
			cout<<cnt<<"\n";
		}
	}
	else if (c==3||c==4)
	{
		for (int i=1;i<n;i++)
		{
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			cnt=0;
			dfs2(s,0);
			long long lens=e[s].size(),mx=0,ff=0;
			for (int i=0;i<lens;i++)
			{
				long long to=e[s][i];
				if (to==t) ff=1;
				if (siz[to]>mx)
				{
					mx=siz[to];
				}
			}
			if (ff==1&&siz[t]==mx) cnt=1;
			cout<<cnt<<"\n";
		}
	}
	return 0;
}
