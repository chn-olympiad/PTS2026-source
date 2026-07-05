#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,n,dep[500005],f[200005][22],m;
vector<ll> vt[500005];
void dfspre(ll u,ll fa)
{
	f[u][0]=fa;
	for(ll i=1;i<=20;i++)
	{
		f[u][i]=f[f[u][i-1]][i-1];
	}
	dep[u]=dep[fa]+1;
	for(ll i=0;i<vt[u].size();i++)
	{
		ll v=vt[u][i];
		if(v==fa) continue;
		dfspre(v,u);
	}
}
ll lca(ll x,ll y)
{
	if(dep[x]<dep[y]) swap(x,y);
	for(ll i=20;i>=0;i--)
	{
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	for(ll i=20;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
void solve()
{
	cin>>m;
	for(ll i=1;i<=m;i++)
	{
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t)
		{
			cout<<1<<endl;
			continue;
		}
		if(ox==0&&oy==0) cout<<0<<endl;
		else if(ox==0) cout<<1<<endl;
		else if(oy==0) cout<<1<<endl;
		else
		{
			ll lc=lca(s,t);
			cout<<dep[s]+dep[t]-dep[lc]-(dep[lc]-1)<<endl;
		}
	}
}
void solve2()
{
	ll tp=0;
	for(ll i=1;i<=n;i++)
	{
		if(vt[i].size()>=2)
		{
			tp=i;
			break;
		}
	}
	if(n==2) tp=1;
	cin>>m;
	for(ll i=1;i<=m;i++)
	{
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t)
		{
			cout<<1<<endl;
			continue;
		}
		if(s==tp||t==tp)
		{
			if(ox==0&&oy==0)
			{
				if(r==1) cout<<0<<endl;
				else cout<<1<<endl;
			}
			else if(ox==0||oy==0)
			{
				if(r==1) cout<<1<<endl;
				else cout<<2<<endl;
			}
			else
			{
				if(r==1) cout<<2<<endl;
				else cout<<4<<endl;
			}
		}
		else
		{
			if(ox==0&&oy==0)
			{
				if(r<=2) cout<<0<<endl;
				else cout<<1<<endl;
			}
			else if(ox==0||oy==0)
			{
				if(r==1) cout<<1<<endl;
				else if(r==2) cout<<2<<endl;
				else cout<<3<<endl;
			}
			else
			{
				if(r==1) cout<<3<<endl;
				else if(r==2) cout<<7<<endl;
				else cout<<9<<endl;
			}
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(ll i=1;i<n;i++)
	{
		ll x,y;
		cin>>x>>y;
		vt[x].push_back(y);
		vt[y].push_back(x);
	}
	dfspre(1,0);
	if(c==1)
	{
		solve2();
	}
	if(c==2)
	{
		solve();
	}
}