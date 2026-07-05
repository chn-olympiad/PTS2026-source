#include<bits/stdc++.h>
using namespace std;
deque<int>q;
int a[255],b[255],c[255];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int op,t;
	cin>>op>>t;
	while(t--)
	{
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(op==3)
		{
			int p=0;
			for(int i=1;i<=n;i++) p^=a[i];
			if(p==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}
			else
			{
				cout<<"No\n";
			}
			continue;
		}
		if(op<=2)
		{
			bool fl=0;
			for(int i=0;i<(1<<(n-m));i++)
			{
				for(int j=1;j<=n;j++) q.push_back(a[j]);
				for(int j=1;j<=n-m;j++)
				{
					if(i&(1<<(j-1)))
					{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
					else
					{
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}
				}
				int tot=0;
				while(!q.empty())
				{
					c[++tot]=q.front();
					q.pop_front();
				}
				fl=1;
				for(int i=1;i<=m;i++)
				{
					if(b[i]!=c[i])
					{
						fl=0;
						break;
					}
				}
				if(fl)
				{
					cout<<"Yes\n";
					for(int j=1;j<=n-m;j++)
					{
						if(i&(1<<(j-1))) cout<<2<<' ';
						else cout<<1<<' ';
					}
					cout<<'\n';
					break;
				}
			}
			if(!fl) cout<<"No\n";
			continue;
		}
		int p=0;
		for(int i=1;i<=n;i++) p^=a[i];
		for(int i=1;i<=m;i++) p^=b[i];
		if(p)
		{
			cout<<"No\n";
			continue;
		}
		else
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
			{
				cout<<1<<' ';
			}
			cout<<'\n';
		}
	}
	return 0;
}
