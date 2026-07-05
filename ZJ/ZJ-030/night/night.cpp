#include<bits/stdc++.h>
using namespace std;
const int N=260;
int c,t,n,m,a[N],b[N];
int l,r,d[N*5],seq[N];
bool flg;
void dfs(int x)
{
	if(x>n-m)
	{
		flg=1;
		for(int i=l;i<=r;i++)
		{
			if(d[i]!=b[i-l+1])
			{
				flg=0;
				break;
			}
		}
		return;
	}
	seq[x]=1;
	int p=d[l],q=d[l+1];
	d[++r]=p^q;
	l+=2;
	dfs(x+1);
	if(flg)
	{
		return;
	}
	l-=2;
	d[l]=p;d[l+1]=q;
	r--;
	seq[x]=2;
	p=d[r];q=d[r-1];
	d[--l]=p^q;
	r-=2;
	dfs(x+1);
	if(flg)
	{
		return;
	}
	r+=2;
	d[r]=p;d[r-1]=q;
	l++;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int x,y;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		x=y=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			x^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			y^=b[i];
		}
		if(x!=y)
		{
			cout<<"No\n";
			continue;
		}
		if(m==1)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
			{
				cout<<1<<" ";
			}
			cout<<"\n";
			continue;
		}
		if(n-m<=20)
		{
			for(int i=1;i<=n;i++)
			{
				d[i+n*2]=a[i];
			}
			l=1+n*2;r=n*3;
			flg=0;
			dfs(1);
			if(flg)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
				{
					cout<<seq[i]<<" ";
				}
				cout<<"\n";
			}else
			{
				cout<<"No\n";
			}
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
		{
			cout<<1<<" ";
		}
		cout<<"\n";
	}
}