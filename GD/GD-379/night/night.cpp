#include<bits/stdc++.h>
#define int long long//long long long long long long long long long long
using namespace std;
int csd,q,n,m,a[260],b[260],f[260];
deque<int> d;
bool ans=false;
void dfs(int x)
{
	if(ans) return;
	if(x==n-m+1)
	{
		d.clear();
		for(int i=1;i<=n;i++) d.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			if(f[i]==1)
			{
				int x,y;
				x=d.front();
				d.pop_front();
				y=d.front();
				d.pop_front();
				d.push_back(x^y);
			}
			else
			{
				int x,y;
				x=d.back();
				d.pop_back();
				y=d.back();
				d.pop_back();
				d.push_front(x^y);
			}
		}
		for(int i=1;i<=m;i++)
		{
			if(b[i]!=d.front())
			{
				return;
			}
			d.pop_front();
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<f[i]<<" ";
		cout<<"\n";
		ans=true;
		return;
	}
	f[x]=1;
	dfs(x+1);
	f[x]=2;
	dfs(x+1);
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	ans=false;
	dfs(1);
	if(!ans) cout<<"No\n";
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>csd>>q;
	while(q--) solve();
	return 0;
}
