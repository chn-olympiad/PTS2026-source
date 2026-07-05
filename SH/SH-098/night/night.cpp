#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 260
int m,f,a[N],b[N],c[N],ans[N];
void dfs(int pos,int l,int r)
{
	if(f==1) return;
	if(r-l+1==m)
	{
		for(int i=l;i<=r;i++)
		{
			if(a[i]!=b[i-l+1]) return;
		}
		for(int i=1;i<=pos-1;i++) ans[i]=c[i];
		f=1;
		return;
	}
	c[pos]=1;
	int x=(a[l]^a[l+1]);
	swap(a[r+1],x);
	dfs(pos+1,l+2,r+1);
	swap(a[r+1],x);
	c[pos]=2;
	x=(a[r]^a[r-1]);
	swap(a[l-1],x);
	dfs(pos+1,l-1,r-2);
	swap(a[l-1],x);
}
signed main ()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cc,tt;
	cin>>cc>>tt;
	while(tt--)
	{
		f=0;
		int n,s=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i+n],s^=a[i+n];
		for(int i=1;i<=m;i++) cin>>b[i],s^=b[i];
		if(m==1)
		{
			if(s!=0) cout<<"No"<<endl;
			else
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<endl;
			}
			continue;
		}
		dfs(1,n+1,2*n);
		if(f==1)
		{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<ans[i]<<" ";
			cout<<endl;
		}
		else cout<<"No"<<endl;
	}
	return 0;
}
//12
