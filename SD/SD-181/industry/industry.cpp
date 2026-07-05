#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n;
vector<int> g[N];
void solve1()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u); 
	}
	int root=0;
	for(int i=1;i<=n;i++)
		if(g[i].size()==n-1) root=i;
	int m;
	cin>>m;
	while(m--)
	{
		int s,t,opx,opy,r;
		cin>>s>>t>>opx>>opy>>r;
		int ans=0;
		int l;
		if(s==t)  l=1;
		else if(s==root||t==root) l=2;
		else l=3;
		if(r==1)
		{
			if(opx&&opy) ans=l;
			else if(opx||opy) ans=1;
			else  ans=(l==1);
		}
		else if(r==2)
		{
			if(opx&&opy)
			{
				if(l==1) ans=1;
				else if(l==2) ans=4;
				else ans=7;
			}
			else if(opx||opy)
			{
				if(l==1) ans=1;
				else ans=2;
			}
			else ans=(l<=2);
		}
		else
		{
			if(opx&&opy) ans=l*l;
			else if(opx||opy) ans=l;
			else ans=1;
		}
		cout<<ans<<endl;
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if(c==1) solve1();
	return 0;
}

