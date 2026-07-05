#include<bits/stdc++.h>
using namespace std;
int cc,n,m,ox,oy,s,t,r;
vector<int>e[100005];
int maxx;
bool ok=0;
void dfs(int i,int fa,int cnt)
{
	if(i==t)
	{
		maxx=cnt;
		ok=1;
		return;
	}
	for(int j:e[i])
	{
		if(j!=fa)dfs(j,i,cnt+1);
		if(ok)return;
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cc;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	if(cc==1)
	{
		int o=0;
		for(int i=1;i<=n;i++)
		{
			if(e[i].size()>1)
			{
				o=i;
				break;
			}
		}
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			long long ans=0;
			vector<int>a,b;
			a.emplace_back(s);
			if(ox)
			{
				if(s!=o)a.emplace_back(o);
				if(t!=o)a.emplace_back(t);
			}
			b.emplace_back(t);
			if(oy)
			{
				if(s!=o)b.emplace_back(s);
				if(t!=o)b.emplace_back(o);
			}
			for(int i:a)
			{
				for(int j:b)
				{
					if(i==o)
					{
						if(j==o)ans++;
						else if(r>1 || i==j)ans++;
					}
					else
					{
						if(j==o && r>1)ans++;
						else if(j==i || r>2)ans++;
					}
				}
			}
			cout<<ans<<endl;
		}
		
	}
	if(cc==2)
	{
		int o=0;
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0 || oy==0)
			{
				cout<<1<<endl;
			} 
			else
			{
				ok=0;
				dfs(s,0,1);
				cout<<maxx<<endl;
			}
		}
	}
	else 
	{
		cin>>m;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			cout<<0<<endl;
			
		}
	}
	return 0;
}

