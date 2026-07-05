#include<bits/stdc++.h>
using namespace std;
#define int long long
int q[205],l=100,r=100; 
char ch[205];
int n,a[205],b[205],m,f,c,t;
void dfs(int x)
{
	
	if (r-l==m)
	{
//	{for (int i=l;i<r;i++)
//	{
//		cout<<q[i]<<' ';
//	}
//	cout<<'\n';
		int j=1;
		for (int i=l;i<r;i++)
		{
			if (q[i]!=b[i-l+1])
			{
				return;
			}
		}
		cout<<"Yes\n";
		for (int i=1;i<=n-m;i++)
		{
			cout<<ch[i]<<' ';
		}
		cout<<'\n';
		f=1;
		return;
	}
	int a=q[r-1],b=q[r-2];
	r-=2;
	q[--l]=a^b;
	ch[x]='2';
	dfs(x+1);
	r+=2;
	q[r-1]=a,q[r-2]=b;
	
	l++;
	if (f)
	{
		return;
	}
	a=q[l],b=q[l+1];
	l+=2;
	q[r++]=a^b;
	ch[x]='1';
	dfs(x+1);
	l-=2;
	q[l]=a,q[l+1]=b;
	r--;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while (t--)
	{
		cin>>n>>m;
		f=0;
		int x,y=0;
		l=100,r=100;
		for (int i=1;i<=n;i++)
		{
			cin>>x;
			q[r++]=x;
			if (c==3)
			{
				y^=x;
			}
		}
		
		for (int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if (c==3)
		{
			if (y==b[1])
			{
				cout<<"Yes\n";
				for (int i=1;i<=n-m;i++)
				{
					cout<<1<<' ';
				}
			}
			else
			{
				cout<<"No\n";
			}
			continue;
		}
//		if (c>=7&&c<=11)
//		{
//			int cnt=4,x=0;
//			for (int i=l+3;i<r;i++)
//			{
//				x^=a[i];
//				if (cnt<m&&x==b[cnt])
//				{
//					cnt++;
//					x=0;
//				}
//			}
//			if (cnt<m||x!=b[m])
//			{
//				
//			}
//		}
		dfs(1);
		if (f==0)
		{
			cout<<"No\n";
		}
	}
	return 0;
}
		
