#include<iostream>
#include<cstdio>
using namespace std;
int a[100005];
int b[100005];
int k[100005];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		if(c>=4)
		{
			cout<<"No\n";
			continue;
		} 
		int n,m;
		cin>>n>>m;
		if(m==1)
		{
			a[0]=0;
			for(int i=1;i<=n;i++)
				cin>>a[1],a[0]^=a[1];
			cin>>a[1];
			if(a[1]==a[0])
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++)
					cout<<"1 ";
				cout<<'\n';
			}
			else
				cout<<"No\n";
			continue;
		}
		for(int i=1;i<=100+n;i++)
			k[i]=0;
		for(int i=101;i<=100+n;i++)
			cin>>k[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		int q=n-m;
		int l=101,r=100+n;
		int flg=1;
		for(int p=0;p<(1<<q);p++)
		{
			l=101,r=100+n;
			int e=p;
			for(int i=1;i<=100+n;i++)
				a[i]=k[i];
			for(int i=1;i<=q;i++)
			{
				if(e%2==0)
				{
					a[++r]=a[l]^a[l+1];
					l+=2;
				}
				else
				{
					a[--l]=a[r]^a[r-1];
					r-=2;
				}
				e/=2;
			}
			int tag=1;
			for(int i=l;i<=r;i++)
			{
				if(a[i]!=b[i-l+1])
					tag=0;
			}
			if(tag)
			{
				cout<<"Yes\n";
				flg=0;
				for(int i=1;i<=q;i++)
					cout<<p%2+1<<" ",p/=2;
				cout<<endl;
				break;
			}
		}
		if(flg)
			cout<<"No\n";
	}
	return 0;
}
