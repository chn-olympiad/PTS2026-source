#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[20],b[20],c[20];
bool check()
{
	int len=n;
	int d[20];
	for(int i=1;i<=n;i++) d[i]=a[i];
	for(int i=1;i<=n-m;i++)
	{
		if(c[i]==1)
		{
			int x=d[1]^d[2];
			for(int i=1;i<=len-2;i++) d[i]=d[i+2];
			d[len-1]=x;
			len--;
		}
		else
		{
			int x=d[len]^d[len-1];
			for(int i=len-1;i>=2;i--) d[i]=d[i-1];
			d[1]=x;
			len--;
		}
	}
	for(int i=1;i<=m;i++)
		if(d[i]!=b[i]) return 0;
	return 1;
}
bool dfs(int k)
{
	if(k==n-m+1) return check();
	c[k]=1;
	if(dfs(k+1)) return 1;
	c[k]=2;
	if(dfs(k+1)) return 1;
	return 0;
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(dfs(1))
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<c[i]<<' ';
		cout<<'\n';
	}
	else cout<<"No\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
