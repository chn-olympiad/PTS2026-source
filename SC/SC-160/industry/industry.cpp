#include<bits/stdc++.h>
using namespace std;
int c,n,m,head[100002],tot,d[100002];
struct edge
{
	int v,nxt;
}eg[200002];
void add(int u,int v)
{
	eg[++tot].v=v;
	eg[tot].nxt=head[u];
	head[u]=tot;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(1)
	{
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			add(u,v);
			add(v,u);
			d[u]++,d[v]++;
		}
		for(int i=1;i<=n;i++)
		{
			if(d[i]!=1)
			{
				cin>>m;
				while(m--)
				{
					int s,t,ox,oy,r;
					cin>>s>>t>>ox>>oy>>r;
					int ans=0;
					if(s==t) ans++;
					else if(ox==0&&oy==0)
					{
						if(r>=2&&(s==i||t==i)||r>=3)
							ans++;
					}
					else if(ox==0&&oy==1)
					{
						ans++;
						if(r>=2) ans++;
						if(s!=i&&t!=i&&r>=3) ans++;
					}
					else if(ox==1&&oy==0)
					{
						ans++;
						if(r>=2) ans++;
						if(s!=i&&t!=i&&r>=3) ans++;
					}
					else if(ox==1&&oy==1)
					{
						ans+=2;
						if(r>=2) ans+=2;
						if(s!=i&&t!=i&&r>=3) ans+=2;
					}
					cout<<ans<<"\n";
				}
				return 0;
			}
		}
	}
	return 0;
}