#include<bits/stdc++.h>
using namespace std;
int a[905],b[205],ans=1,yl[905],cz[205],K;
int dfs(int l,int r,int k)
{
	// cout<<"lrk="<<l<<' '<<r<<' '<<k<<'\n';
	if(k==0)
	{
		// for(int i=l;i<=r;i++) cout<<a[i]<<' ';cout<<'\n';
		for(int i=l;i<=r;i++)
			if(a[i]!=b[i-l+1])
				return 1;
		cout<<"Yes\n";
		for(int i=1;i<=K;i++) cout<<cz[i]<<' ';
		cout<<'\n';
		return ans=0;
	}
	int x=a[r+1];
	a[r+1]=a[l]^a[l+1];
	cz[++K]=1;
	dfs(l+2,r+1,k-1);
	a[r+1]=x;
	K--;
	if(ans==0) return 0;

	x=a[l-1];
	a[l-1]=a[r]^a[r-1];
	cz[++K]=2;
	dfs(l-1,r-2,k-1);
	a[l-1]=x;
	K--;
	return ans;
}
void Main()
{
	int n,m,s=0;
	cin>>n>>m;ans=1;
	for(int i=1;i<=n;i++) cin>>a[i+n+m],s^=a[i+n+m];
	for(int i=1;i<=m;i++) cin>>b[i],s^=b[i];
	if(s!=0)
	{
		cout<<"No\n";
		return ;
	}
	if(n>=20)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
	}
	else if(dfs(1+n+m,n+n+m,n-m)) cout<<"No\n";
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	cin>>T>>T;
	while(T--)
	 Main();
	return 0;
}