#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll dep[100005],fa[100005][25];
vector<ll>ed[100005];
void dfs(ll x,ll y)
{
	dep[x]=dep[y]+1;
	fa[x][0]=y;
	for(int i=1;i<=17;i++)
	{
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}
	for(int i=0;i<ed[x].size();i++)
	{
		ll q=ed[x][i];
		if(q!=y)
		{
			dfs(q,x);
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	ll n;
	cin>>n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		ll q,w;
		cin>>q>>w;
		ed[q].push_back(w);
		ed[w].push_back(q);
	}
	dfs(1,0);
	ll m;
	cin>>m;
	while(m--)
	{
		ll q,w,e,r,t;
		cin>>q>>w>>e>>r>>t;
		if(!e&&!r)
		{
			if(q==w)
			{
				cout<<1<<"\n";
			}
			else
			{
				cout<<0<<"\n";
			}
			continue;
		}
		if(!e||!r)
		{
			cout<<1<<"\n";
			continue;
		}
		ll a=q;
		ll b=w;
		if(dep[a]<dep[b])swap(a,b);
		for(int i=17;i>=0;i--)
		{
			if(dep[fa[a][i]]>=dep[b])
			{
				a=fa[a][i];
			}
		}
		for(int i=17;i>=0;i--)
		{
			if(fa[a][i]!=fa[b][i])
			{
				a=fa[a][i];
				b=fa[b][i];
			}
		}
		a=fa[a][0];
		cout<<dep[q]+dep[w]-dep[a]*2+1<<"\n";
	}
	return 0;
}
